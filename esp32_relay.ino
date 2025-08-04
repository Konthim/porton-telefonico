#include <WiFi.h>
#include <WebServer.h>

// Configuración del relé
#define RELAY_PIN 16
#define RELAY_TIME 2000  // 2 segundos activado

// Configuración WiFi
const char* ssid = "TU_WIFI";
const char* password = "TU_PASSWORD";

WebServer server(80);

void setup() {
  Serial.begin(115200);
  
  // Configurar pin del relé
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
  Serial.println("Relé inicializado en LOW");
  
  // Conectar WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Conectando WiFi...");
  }
  
  Serial.println("WiFi conectado");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  
  // Test inicial del relé
  Serial.println("Test inicial del relé...");
  digitalWrite(RELAY_PIN, HIGH);
  delay(500);
  digitalWrite(RELAY_PIN, LOW);
  Serial.println("Test completado");
  
  // Configurar endpoint para activar relé
  server.on("/relay/on", HTTP_POST, [](){
    Serial.println("=== ACTIVANDO RELÉ ===");
    Serial.print("Estado antes: ");
    Serial.println(digitalRead(RELAY_PIN));
    
    digitalWrite(RELAY_PIN, HIGH);
    Serial.print("Estado después de HIGH: ");
    Serial.println(digitalRead(RELAY_PIN));
    
    delay(RELAY_TIME);
    
    digitalWrite(RELAY_PIN, LOW);
    Serial.print("Estado después de LOW: ");
    Serial.println(digitalRead(RELAY_PIN));
    Serial.println("=== RELÉ DESACTIVADO ===");
    
    server.send(200, "text/plain", "Relay activated for 2 seconds");
  });
  
  server.begin();
  Serial.println("Servidor HTTP iniciado");
}

void loop() {
  server.handleClient();
}