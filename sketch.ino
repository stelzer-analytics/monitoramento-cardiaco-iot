#include <WiFi.h>
#include <PubSubClient.h>

// Troque o identificador para evitar conflitos com outros usuários.
const char* id = "julio-ods3-2026";
const char* base = "mackenzie/julio-ods3-2026";
WiFiClient wifi;
PubSubClient mqtt(wifi);
String comando, leitura, resposta;
unsigned long ultimo = 0;

void recebe(char* topico, byte* dados, unsigned int tamanho) {
  String valor;
  for (unsigned int i = 0; i < tamanho; i++) valor += (char)dados[i];
  valor.trim();
  if (String(topico) != comando || (valor != "ON" && valor != "OFF")) return;
  unsigned long inicio = millis();
  digitalWrite(25, valor == "ON" ? HIGH : LOW);
  unsigned long tempo = millis() - inicio;
  String msg = "estado=" + valor + "; processamento_local_ms=" + String(tempo);
  mqtt.publish(resposta.c_str(), msg.c_str());
  Serial.println("Comando aplicado: " + msg);
}

void setup() {
  Serial.begin(115200);
  pinMode(25, OUTPUT);
  comando = String(base) + "/comando";
  leitura = String(base) + "/sensor";
  resposta = String(base) + "/estado";
  WiFi.begin("Wokwi-GUEST", "", 6);
  Serial.print("Conectando Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println(" conectado: " + WiFi.localIP().toString());
  mqtt.setServer("broker.hivemq.com", 1883);
  mqtt.setCallback(recebe);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) return;
  if (!mqtt.connected()) {
    Serial.println("Conectando MQTT...");
    if (mqtt.connect(id)) { mqtt.subscribe(comando.c_str()); Serial.println("MQTT conectado"); }
    else { delay(2000); return; }
  }
  mqtt.loop();
  if (millis() - ultimo >= 1000) {
    ultimo = millis();
    int amostra = analogRead(34);
    String msg = "valor=" + String(amostra) + "; millis=" + String(millis());
    mqtt.publish(leitura.c_str(), msg.c_str());
    Serial.println("Publicacao: " + msg);
  }
}
