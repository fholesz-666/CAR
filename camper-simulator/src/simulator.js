import {BatteryModel} from './battery.js';
import {Lights} from './lights.js';
import {Water} from './water.js';
import {Climate} from './climate.js';
import {Devices} from './devices.js';
import {Sensors} from './sensors.js';
import {Automation} from './automation.js';

export class Simulator {
  constructor() {
    this.battery = new BatteryModel();
    this.lights = new Lights();
    this.water = new Water();
    this.climate = new Climate();
    this.devices = new Devices();
    this.sensors = new Sensors();
    this.automation = new Automation(this);
    this.logs = [];
    this.scenario = 'Letní den';
    this.config = {
      network: { hostname: 'camper-simulator', mqttHost: 'localhost', mqttPort: 1883, otaEnabled: false },
      pinMap: [
        { key: 'lightMain', device: 'Hlavní LED světlo', gpio: 25, module: 'MOSFET PWM IN1', power: '12V LED', signal: 'PWM' },
        { key: 'lightKitchen', device: 'Kuchyňské světlo', gpio: 26, module: 'MOSFET PWM IN2', power: '12V LED', signal: 'PWM' },
        { key: 'lightBed', device: 'Světlo postel', gpio: 27, module: 'MOSFET PWM IN3', power: '12V LED', signal: 'PWM' },
        { key: 'lightOutside', device: 'Venkovní světlo', gpio: 14, module: 'MOSFET PWM IN4', power: '12V LED', signal: 'PWM' },
        { key: 'relayPump', device: 'Vodní čerpadlo', gpio: 33, module: 'Relé', power: '12V', signal: 'DIGITAL' },
        { key: 'i2cSda', device: 'I2C SDA', gpio: 21, module: 'INA228 + MPU6050', power: '3.3V', signal: 'I2C' },
        { key: 'i2cScl', device: 'I2C SCL', gpio: 22, module: 'INA228 + MPU6050', power: '3.3V', signal: 'I2C' }
      ]
    };
  }
  loadWatts() { return this.lights.load() + this.climate.load() + this.devices.load(); }
  tick(dt = 1) { this.automation.tick(); this.battery.tick(dt, this.loadWatts()); }
  status() {
    const battery = this.battery.state();
    const solarRaw = this.battery.solarState();
    return {
      schema: 'camper.state.v1',
      device: { hostname: 'camper-simulator', ip: '127.0.0.1', wifi: true, rssi: 0 },
      mode: this.scenario,
      updatedAtMs: Date.now(),
      battery,
      solar: { voltage: solarRaw.solar_voltage, current: solarRaw.solar_current, power: solarRaw.solar_power, irradiance: solarRaw.irradiance },
      lights: this.lights.state(),
      water: this.water.state(),
      fan: this.climate.state(),
      devices: this.devices.state(),
      sensors: this.sensors.state(),
      logs: this.logs.slice(0, 30)
    };
  }
  applyScenario(n) {
    this.scenario = n;
    if (n === 'Letní den') { this.battery.solar = 80; this.sensors.night = false; }
    else if (n === 'Noc') { this.battery.solar = 0; this.sensors.night = true; this.lights.items.main = { ...this.lights.items.main, on: true, brightness: 35 }; }
    else if (n === 'Deštivý den') { this.battery.solar = 10; this.sensors.night = false; }
    else if (n === 'Nouzový stav') { this.battery.soc = 10; this.water.fresh = 5; this.water.waste = 95; }
    this.log('scenario ' + n);
  }
  updateConfig(patch) { this.config = { ...this.config, ...patch, network: { ...this.config.network, ...(patch.network || {}) } }; this.log('config updated'); }
  log(message, level = 'info', source = 'simulator') { this.logs.unshift({ ms: Date.now(), level, source, message }); this.logs = this.logs.slice(0, 80); }
}
