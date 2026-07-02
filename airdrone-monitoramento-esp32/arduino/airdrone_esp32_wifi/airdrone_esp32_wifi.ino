#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>


const char* WIFI_SSID = "SEU_WIFI";
const char* WIFI_PASS = "SUA_SENHA";


#define PIN_DHT 15
#define TIPO_DHT DHT22

#define PIN_LDR 1
#define PIN_MQ 2

#define PIN_BUZZER 16
#define LED_VERMELHO 17
#define LED_VERDE 18


#define LIMITE_CO_ALERTA 70.0
#define LIMITE_TEMP_ALERTA 35.0
#define LIMITE_UMIDADE_ALERTA 85.0
#define LIMITE_LUZ_ALERTA 18000


DHT dht(PIN_DHT, TIPO_DHT);
WebServer server(80);


unsigned long ultimoPrint = 0;
unsigned long ultimoBip = 0;

float co = 0.0;
float temperatura = 0.0;
float umidade = 0.0;

int mqRaw = 0;
int ldrRaw = 0;
int luminosidade = 0;

bool alertaGeral = false;
bool alertaCO = false;
bool alertaTemp = false;
bool alertaUmidade = false;
bool alertaLuz = false;

bool estadoBuzzer = false;


void enviarCors() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.sendHeader("Cache-Control", "no-store");
}

void handleOptions() {
  enviarCors();
  server.send(204);
}


float calcularCOEstimado(int valorRaw) {

  float ppm = map(valorRaw, 0, 4095, 0, 100);

  if (ppm < 0) ppm = 0;
  if (ppm > 100) ppm = 100;

  return ppm;
}

int calcularLuminosidade(int valorRaw) {
  int lux = map(valorRaw, 0, 4095, 0, 20000);

  if (lux < 0) lux = 0;
  if (lux > 20000) lux = 20000;

  return lux;
}

void lerSensores() {
  temperatura = dht.readTemperature();
  umidade = dht.readHumidity();

  if (isnan(temperatura)) {
    temperatura = 0;
  }

  if (isnan(umidade)) {
    umidade = 0;
  }

  mqRaw = analogRead(PIN_MQ);
  ldrRaw = analogRead(PIN_LDR);

  co = calcularCOEstimado(mqRaw);
  luminosidade = calcularLuminosidade(ldrRaw);
}


void verificarAlertas() {
  alertaCO = co >= LIMITE_CO_ALERTA;
  alertaTemp = temperatura >= LIMITE_TEMP_ALERTA;
  alertaUmidade = umidade >= LIMITE_UMIDADE_ALERTA;
  alertaLuz = luminosidade >= LIMITE_LUZ_ALERTA;

  alertaGeral = alertaCO || alertaTemp || alertaUmidade || alertaLuz;
}

void ligarAlerta() {
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_VERMELHO, HIGH);

  if (millis() - ultimoBip >= 300) {
    ultimoBip = millis();
    estadoBuzzer = !estadoBuzzer;

    if (estadoBuzzer) {
      tone(PIN_BUZZER, 1200);
    } else {
      noTone(PIN_BUZZER);
    }
  }
}

void ligarNormal() {
  digitalWrite(LED_VERDE, HIGH);
  digitalWrite(LED_VERMELHO, LOW);
  noTone(PIN_BUZZER);
  estadoBuzzer = false;
}

void atualizarSaidas() {
  if (alertaGeral) {
    ligarAlerta();
  } else {
    ligarNormal();
  }
}


String montarJson() {
  String statusTexto = alertaGeral ? "ALERTA" : "NORMAL";

  String json = "{";
  json += "\"co\":" + String(co, 1) + ",";
  json += "\"temperatura\":" + String(temperatura, 1) + ",";
  json += "\"umidade\":" + String(umidade, 1) + ",";
  json += "\"luminosidade\":" + String(luminosidade) + ",";
  json += "\"mqRaw\":" + String(mqRaw) + ",";
  json += "\"ldrRaw\":" + String(ldrRaw) + ",";
  json += "\"alerta\":" + String(alertaGeral ? "true" : "false") + ",";
  json += "\"alertaCO\":" + String(alertaCO ? "true" : "false") + ",";
  json += "\"alertaTemp\":" + String(alertaTemp ? "true" : "false") + ",";
  json += "\"alertaUmidade\":" + String(alertaUmidade ? "true" : "false") + ",";
  json += "\"alertaLuz\":" + String(alertaLuz ? "true" : "false") + ",";
  json += "\"status\":\"" + statusTexto + "\",";
  json += "\"timestamp\":" + String(millis());
  json += "}";

  return json;
}


void handleDados() {
  enviarCors();
  server.send(200, "application/json", montarJson());
}

void handleRaiz() {
  enviarCors();

  String html = "";
  html += "<!DOCTYPE html>";
  html += "<html lang='pt-BR'>";
  html += "<head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<title>AirDrone ESP32-S3</title>";
  html += "<style>";
  html += "body{font-family:Arial;background:#eaf4fc;color:#0b3d66;padding:30px;}";
  html += ".card{background:white;padding:20px;border-radius:14px;max-width:500px;box-shadow:0 10px 25px rgba(0,0,0,.12);}";
  html += "a{color:#155bb5;font-weight:bold;}";
  html += "</style>";
  html += "</head>";
  html += "<body>";
  html += "<div class='card'>";
  html += "<h1>AirDrone ESP32-S3 Online</h1>";
  html += "<p>Sistema de monitoramento ambiental em tempo real.</p>";
  html += "<p>Rota de telemetria: <b>/dados</b></p>";
  html += "<p><a href='/dados'>Abrir dados em JSON</a></p>";
  html += "</div>";
  html += "</body>";
  html += "</html>";

  server.send(200, "text/html", html);
}


void conectarWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  Serial.println("Conectando ao Wi-Fi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi conectado!");
  Serial.print("IP do ESP32: ");
  Serial.println(WiFi.localIP());
}


void imprimirSerial() {
  if (millis() - ultimoPrint >= 1000) {
    ultimoPrint = millis();

    Serial.println("------------------------------------");
    Serial.println(montarJson());

    Serial.print("CO: ");
    Serial.print(co);
    Serial.println(" ppm");

    Serial.print("MQ bruto: ");
    Serial.println(mqRaw);

    Serial.print("Temperatura: ");
    Serial.print(temperatura);
    Serial.println(" C");

    Serial.print("Umidade: ");
    Serial.print(umidade);
    Serial.println(" %");

    Serial.print("Luminosidade: ");
    Serial.print(luminosidade);
    Serial.println(" lx");

    Serial.print("LDR bruto: ");
    Serial.println(ldrRaw);

    Serial.print("Status: ");
    Serial.println(alertaGeral ? "ALERTA" : "NORMAL");

    Serial.print("Rota: http://");
    Serial.print(WiFi.localIP());
    Serial.println("/dados");
  }
}


void setup() {
  Serial.begin(115200);
  delay(3000);

  pinMode(PIN_LDR, INPUT);
  pinMode(PIN_MQ, INPUT);

  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);

  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_VERMELHO, LOW);
  noTone(PIN_BUZZER);

  dht.begin();

  Serial.println();
  Serial.println("====================================");
  Serial.println("AIRDRONE - ESP32-S3");
  Serial.println("Monitoramento ambiental em tempo real");
  Serial.println("------------------------------------");
  Serial.println("DHT -> GPIO 15");
  Serial.println("LDR -> GPIO 1");
  Serial.println("MQ -> GPIO 2");
  Serial.println("Buzzer -> GPIO 16");
  Serial.println("LED vermelho -> GPIO 17");
  Serial.println("LED verde -> GPIO 18");
  Serial.println("====================================");

  conectarWiFi();

  server.on("/", HTTP_GET, handleRaiz);
  server.on("/dados", HTTP_GET, handleDados);
  server.on("/dados", HTTP_OPTIONS, handleOptions);

  server.begin();

  Serial.println("Servidor HTTP iniciado.");
}


void loop() {
  server.handleClient();

  lerSensores();
  verificarAlertas();
  atualizarSaidas();
  imprimirSerial();

  delay(200);
}