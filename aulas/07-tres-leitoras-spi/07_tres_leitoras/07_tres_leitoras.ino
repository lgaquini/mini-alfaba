/*
 * Aula 07 - Três leitoras RC522 no mesmo barramento SPI
 *
 * Compartilhados: SCK (D13), MOSI (D11), MISO (D12), RST (D9)
 * Individuais (SS/SDA): leitora 1 = D10, leitora 2 = D8, leitora 3 = D7
 * Ver docs/pinagem.md
 */

#include <SPI.h>
#include <MFRC522.h>

const byte NUM_LEITORAS = 3;
const byte PINO_RST = 9;
const byte PINOS_SS[NUM_LEITORAS] = {10, 8, 7};
const byte BLOCO_LETRA = 4;

MFRC522 leitoras[NUM_LEITORAS];
MFRC522::MIFARE_Key chave;

// Lê a letra gravada na tag (aula 06). Devolve false se não conseguir.
bool lerLetra(MFRC522 &leitora, String &letra) {
  MFRC522::StatusCode status = leitora.PCD_Authenticate(
      MFRC522::PICC_CMD_MF_AUTH_KEY_A, BLOCO_LETRA, &chave, &(leitora.uid));
  if (status != MFRC522::STATUS_OK) return false;

  byte buffer[18];
  byte tamanho = sizeof(buffer);
  status = leitora.MIFARE_Read(BLOCO_LETRA, buffer, &tamanho);
  if (status != MFRC522::STATUS_OK) return false;

  letra = "";
  for (byte i = 0; i < 16 && buffer[i] != 0; i++) {
    letra += (char)buffer[i];
  }
  return true;
}

void setup() {
  Serial.begin(9600);
  SPI.begin();

  for (byte i = 0; i < 6; i++) chave.keyByte[i] = 0xFF;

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

      String letra;
      if (lerLetra(leitoras[n], letra)) {
        if (letra.length() == 0) {
          Serial.println("tag sem letra gravada (use a aula 06)");
        } else {
          Serial.print("letra \"");
          Serial.print(letra);
          Serial.println("\"");
        }
      } else {
        Serial.println("nao consegui ler a letra");
      }

      leitoras[n].PICC_HaltA();
      leitoras[n].PCD_StopCrypto1();
    }
  }
}
