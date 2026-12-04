/* CONFIGURAÇÕES LORA */

#include <HardwareSerial.h>

// Pinos da Serial 2 do ESP32
#define RX2_PIN 16
#define TX2_PIN 17
#define M0 21
#define M1 19
#define LED 13

// Usando a Serial 2 do ESP32
HardwareSerial LoRaSerial(2);

String telemetry_message = "";

void modoReceptor()
{
  // Configurações para modo Receptor
  digitalWrite(M0, LOW);
  digitalWrite(M1, LOW);
  digitalWrite(LED, HIGH);
}

void modoTransmissor()
{
  // Configurações para modo Transmissor
  digitalWrite(M0, LOW);
  digitalWrite(M1, LOW);
}

void setupTelemetry()
{

  pinMode(M0, OUTPUT);
  pinMode(M1, OUTPUT);
  pinMode(LED, OUTPUT);
  modoReceptor();

  // Configuração inicial do LoRa
  LoRaSerial.begin(9600, SERIAL_8N1, RX2_PIN, TX2_PIN);
  while (!LoRaSerial);

  Serial.println("LoRa conectado!");
}

void transmitString(String string)
{
  modoTransmissor();
  LoRaSerial.println(string);
}

// Lê uma linha do LoRa. Retorna true se ela tiver o formato de um JSON completo
bool receiveString()
{
  modoReceptor();
  String new_message = LoRaSerial.readStringUntil('\n');
  new_message.trim(); // remove o '\r' enviado pelo println

  if (!new_message.startsWith("{") || !new_message.endsWith("}"))
  {
    Serial.println("Mensagem incompleta descartada");
    return false;
  }

  telemetry_message = new_message;
  return true;
}
