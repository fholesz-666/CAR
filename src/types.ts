export type LightId='main'|'kitchen'|'bed'|'outside';
export type Direction='inside'|'off'|'outside';
export interface Light{ id:LightId; name:string; on:boolean; brightness:number; minBrightness:number; rgbw?:boolean; color:string; whiteTemp:number; nightMode?:boolean; doorAuto?:boolean; autoOffSec?:number; }
export interface Battery{ soc:number; voltage:number; current:number; power:number; consumedAh:number; chargedAh:number; }
export interface Solar{ voltage:number; current:number; power:number; mode:'clear'|'cloudy'|'night'; irradiance:number; }
export interface WaterTank{ name:string; percent:number; liters:number; capacity:number; sensorType:string; min:number; max:number; alert:number; }
export interface Sensors{ temperatures:Record<string,number>; doorOpen:boolean; smokeAlarm:boolean; pitch:number; roll:number; lux:number; }
export interface Fan{ on:boolean; speed:number; direction:Direction; auto:boolean; }
export interface Device{ id:string; name:string; on:boolean; kind:string; }
export interface PinItem{ device:string; module:string; pin:string; power:string; status:string; signal:string; }
export interface Rule{ name:string; enabled:boolean; when:string[]; then:string[]; }
export interface CamperState{ battery:Battery; solar:Solar; water:{fresh:WaterTank; waste:WaterTank}; lights:Record<LightId,Light>; sensors:Sensors; fan:Fan; devices:Device[]; mode:string; shore230:boolean; updatedAt:string; }
