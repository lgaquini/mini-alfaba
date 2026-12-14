/*
 * Aula 06 - Três leitoras RC522 no mesmo barramento SPI
 *
 * Compartilhados: SCK (GPIO 18), MOSI (GPIO 23), MISO (GPIO 19), RST (GPIO 22)
 * Individuais (SS/SDA): leitora 1 = GPIO 5, leitora 2 = GPIO 17, leitora 3 = GPIO 16
 * Ver docs/pinagem.md
 */

#include <SPI.h>
#include <MFRC522.h>

const byte NUM_LEITORAS = 3;
const byte PINO_RST = 22;
const byte PINOS_SS[NUM_LEITORAS] = {5, 17, 16};

MFRC522 leitoras[NUM_LEITORAS];

// ------------- Dicionário (cole aqui o que você montou na aula 05) -------------
struct Cadastro {
  const char *uid;
  const char *letra;
};

const Cadastro DICIONARIO[] = {
  {"00 00 00 01", "O"},
  {"00 00 00 02", "L"},
  {"00 00 00 03", "Á"},
};
const byte TAMANHO_DICIONARIO = sizeof(DICIONARIO) / sizeof(DICIONARIO[0]);

// Transforma o UID lido em texto, no formato "A3 4F 12 9B" (aula 05)
String uidParaTexto(const MFRC522::Uid &uid) {
  String texto = "";
  for (byte i = 0; i < uid.size; i++) {
    if (i > 0) texto += ' ';
    if (uid.uidByte[i] < 0x10) texto += '0';
    texto += String(uid.uidByte[i], HEX);
  }
  texto.toUpperCase();
  return texto;
}

// Procura o UID no dicionário. Devolve a letra, ou "" se a tag não foi cadastrada.
String buscarLetra(const String &uid) {
  for (byte i = 0; i < TAMANHO_DICIONARIO; i++) {
    if (uid == DICIONARIO[i].uid) return DICIONARIO[i].letra;
  }
  return "";
}

void setup() {
  Serial.begin(115200);
  SPI.begin();

  for (byte n = 0; n < NUM_LEITORAS; n++) {
    leitoras[n].PCD_Init(PINOS_SS[n], PINO_RST);
    Serial.print("Leitora ");
    Serial.print(n + 1);
    Serial.print(" (SS no pino ");
    Serial.print(PINOS_SS[n]);
    Serial.print(") - ");
    leitoras[n].PCD_DumpVersionToSerial();
  }
  // Depois de iniciar todas, mantemos o RST firme em HIGH (leitoras ligadas)
  pinMode(PINO_RST, OUTPUT);
  digitalWrite(PINO_RST, HIGH);

  Serial.println("Aproxime tags das leitoras...");
}

void loop() {
  for (byte n = 0; n < NUM_LEITORAS; n++) {
    if (leitoras[n].PICC_IsNewCardPresent() && leitoras[n].PICC_ReadCardSerial()) {
      Serial.print("Leitora ");
      Serial.print(n + 1);
      Serial.print(": ");

      String uid = uidParaTexto(leitoras[n].uid);
      String letra = buscarLetra(uid);
      Serial.print(uid);
      if (letra.length() > 0) {
        Serial.print(" -> letra \"");
        Serial.print(letra);
        Serial.println("\"");
      } else {
        Serial.println(" -> tag nao cadastrada (veja a aula 05)");
      }

      leitoras[n].PICC_HaltA();
    }
  }
}
