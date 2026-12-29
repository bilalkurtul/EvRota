#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
constexpr int OUT=26;
const char* SSID="EvRota-ESP32";
const char* PASS="change-this-12"; // Replace with your own 8+ char password.
WebServer server(80);
bool on=false;
void apply(){ digitalWrite(OUT,on?HIGH:LOW); }
void setup(){
 Serial.begin(115200); pinMode(OUT,OUTPUT); on=false; apply();
 if(strlen(PASS)<8){Serial.println("AP password must be 8+ chars");while(true)delay(1000);}
 WiFi.mode(WIFI_AP); if(!WiFi.softAP(SSID,PASS)){Serial.println("AP failed");while(true)delay(1000);}
 server.on("/",HTTP_GET,[]{server.send(200,"text/html; charset=utf-8",R"HTML(<!doctype html><meta charset="utf-8"><meta name="viewport" content="width=device-width"><title>EvRota</title><style>body{font:20px system-ui;max-width:600px;margin:40px auto;background:#101a27;color:#eef}button{padding:14px;margin:6px;background:#65dec9;border:0;border-radius:9px}</style><h1>EvRota</h1><p>ESP32 yerel kontrol paneli</p><p id="s">...</p><button onclick="seto(1)">Aç</button><button onclick="seto(0)">Kapat</button><script>async function load(){let x=await(await fetch('/state')).json();s.textContent=x.on?'Çıkış açık':'Çıkış kapalı'}async function seto(v){await fetch('/out?on='+v,{method:'POST'});load()}setInterval(load,1500);load()</script>)HTML");});
 server.on("/state",HTTP_GET,[]{server.send(200,"application/json",String("{\"on\":")+(on?"true":"false")+"}");});
 server.on("/out",HTTP_POST,[]{if(!server.hasArg("on")||(server.arg("on")!="0"&&server.arg("on")!="1")){server.send(400,"application/json","{\"error\":\"on must be 0 or 1\"}");return;}on=server.arg("on")=="1";apply();server.send(200,"application/json",on?"{\"on\":true}":"{\"on\":false}");});
 server.onNotFound([]{server.send(404,"text/plain","Not found");}); server.begin();Serial.println(WiFi.softAPIP());
}
void loop(){server.handleClient();delay(2);}
