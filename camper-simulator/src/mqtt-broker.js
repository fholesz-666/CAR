import {Aedes} from 'aedes';
import net from 'net';
import {WebSocketServer, createWebSocketStream} from 'ws';
import mqtt from 'mqtt';

export function startMqtt(sim) {
  const broker = new Aedes();
  net.createServer(broker.handle).listen(1883);
  const wss = new WebSocketServer({ port: 9001 });
  wss.on('connection', socket => broker.handle(createWebSocketStream(socket)));
  const client = mqtt.connect('mqtt://localhost:1883');
  client.on('connect', () => client.subscribe(['camper/light/+/set', 'camper/climate/fan/set', 'camper/device/+/set', 'camper/config/set']));
  client.on('message', (topic, buf) => {
    const payload = JSON.parse(buf.toString() || '{}');
    if (topic.startsWith('camper/light/')) sim.lights.set(topic.split('/')[2], payload);
    if (topic === 'camper/climate/fan/set') sim.climate.set(payload);
    if (topic.startsWith('camper/device/')) sim.devices.set(topic.split('/')[2], !!payload.on);
    if (topic === 'camper/config/set') sim.updateConfig(payload);
    sim.log('MQTT ' + topic + ' ' + buf, 'info', 'mqtt');
  });
  setInterval(() => {
    sim.tick(2);
    const state = sim.status();
    const payload = JSON.stringify(state);
    client.publish('camper/status', payload, { retain: true });
    client.publish('camper/state', payload, { retain: true });
    client.publish('camper/config/state', JSON.stringify(sim.config), { retain: true });
  }, 2000);
  return { broker, client };
}
