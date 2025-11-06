#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

#define PIR 4
#define BUZZER 19
#define LED 2
#define BOTtoken "8106254637:AAEf11aL_CwAUDeSs0iuWhGEfXeafMxDcpo"
#define CHAT_ID "7558032227"

const char *ssid = "";//Digite o nome de sua rede Wifi aqui
const char *pw = "";//senha da sua rede Wifi

WiFiClientSecure client;
UniversalTelegramBot *bot;

int leitura = 0;
bool estadoSensor = false;
bool botAtivo = false;

void setup() {
  Serial.begin(115200);
  pinMode(PIR, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);

  Serial.print("Conectando ao WiFi: ");
  WiFi.begin(ssid, pw);
  int tentativas = 0;
  while (WiFi.status() != WL_CONNECTED && tentativas < 20) {
    delay(1000);
    Serial.print(".");
    tentativas++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ WiFi conectado!");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n❌ Falha ao conectar no WiFi.");
  }

  client.setInsecure();
  bot = new UniversalTelegramBot(BOTtoken, client);

  if (bot->sendMessage(CHAT_ID, "🤖 Sistema iniciado!")) {
    botAtivo = true;
    Serial.println("✅ Bot do Telegram ativo!");
  } else {
    botAtivo = false;
    Serial.println("❌ Bot do Telegram não respondeu!");
  }
}

void loop() {
  leitura = digitalRead(PIR);

  if (leitura == HIGH && !estadoSensor) {
    Serial.println("Movimento detectado!");
    digitalWrite(LED,HIGH);
    if (botAtivo) {
      bot->sendMessage(CHAT_ID,
                       "📡 *Sistema de Monitoramento*\n\n"
                       "➡ Status: *Movimento detectado*\n"
                       "➡ Ação: *Alarme ativado*\n\n"
                       "Por favor, verifique o local.",
                       "Markdown");
                        musica();
    } else {
      Serial.println("Bot inativo, não foi possível enviar alerta!");
    }

    estadoSensor = true;
  }

  if (leitura == LOW && estadoSensor) {
    Serial.println("Sem movimento");
    digitalWrite(BUZZER, LOW);
    digitalWrite(LED,LOW);
    estadoSensor = false;
  }

  delay(200);
}

void musica(){
  for (int i = 0; i < 3; i++) {

    // parte 1: tom subindo
    for (int freq = 600; freq <= 1200; freq += 20) {
      tone(buzzerPin, freq);
      delay(10);
    }

    // pausa curta
    noTone(buzzerPin);
    delay(100);

    // parte 2: tom descendo
    for (int freq = 1200; freq >= 600; freq -= 20) {
      tone(buzzerPin, freq);
      delay(10);
    }

    // pausa média
    noTone(buzzerPin);
    delay(300);

    // parte 3: bipes rápidos
    for (int j = 0; j < 4; j++) {
      tone(buzzerPin, 1000);
      delay(150);
      noTone(buzzerPin);
      delay(100);
    }

    // pausa entre cada ciclo
    noTone(buzzerPin);
    delay(1000);
  }

  // desliga o buzzer no final e para tudo
  noTone(buzzerPin);
}
