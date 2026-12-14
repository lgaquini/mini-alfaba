/*
 * Aula 04 - Ler o UID de uma tag com uma leitora RC522
 *
 * Biblioteca: MFRC522 (by GithubCommunity) - instalar pelo Gerenciador de Bibliotecas
 *
 * Ligações (através do 74HC4050, ver docs/pinagem.md):
 *   D13 SCK, D11 MOSI, D12 MISO (direto), D10 SS/SDA leitora 1, D9 RST
 */

#include <SPI.h>
#include <MFRC522.h>

const byte PINO_SS = 10;
const byte PINO_RST = 9;

MFRC522 leitora(PINO_SS, PINO_RST);

void setup() {
  Serial.begin(9600);
  SPI.begin();          // inicia o barramento SPI
  leitora.PCD_Init();   // inicia a leitora

  Serial.print("Leitora 1 - ");
  leitora.PCD_DumpVersionToSerial();  // 0x91/0x92 = OK ; 0x00/0xFF = problema de ligação
  Serial.println("Aproxime uma tag...");
}

void loop() {
  // Existe uma tag nova perto da antena?
  if (!leitora.PICC_IsNewCardPresent()) {
    return;   // não: volta para o começo do loop
  }
  // Conseguimos ler o número de série (UID) dela?
  if (!leitora.PICC_ReadCardSerial()) {
    return;
  }

  Serial.print("UID:");
  for (byte i = 0; i < leitora.uid.size; i++) {
    Serial.print(leitora.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(leitora.uid.uidByte[i], HEX);
  }
  Serial.println();

  MFRC522::PICC_Type tipo = leitora.PICC_GetType(leitora.uid.sak);
  Serial.print("Tipo: ");
  Serial.println(leitora.PICC_GetTypeName(tipo));
  Serial.println();

  leitora.PICC_HaltA();  // manda a tag "dormir" para não ser lida de novo sem parar
}
