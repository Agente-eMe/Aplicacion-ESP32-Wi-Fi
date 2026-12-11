// Servidor HTTP mínimo para probar DomoticaESP32.aia (sin compilar/probar en hardware).
#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "TU_WIFI";
const char* WIFI_PASS = "TU_CLAVE";
const int PIN_LED = 2;    // salida digital (LED integrado en muchas placas)
const int PIN_ADC = 34;   // entrada analógica (0–4095)

WebServer server(80);

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(300);
  Serial.println(WiFi.localIP());   // esta es la IP que va en la app

  server.on("/on",  []() { digitalWrite(PIN_LED, HIGH); server.send(200, "text/plain", "LED ON"); });
  server.on("/off", []() { digitalWrite(PIN_LED, LOW);  server.send(200, "text/plain", "LED OFF"); });
  server.on("/analog", []() { server.send(200, "text/plain", String(analogRead(PIN_ADC))); });
  server.begin();
}

void loop() { server.handleClient(); }
