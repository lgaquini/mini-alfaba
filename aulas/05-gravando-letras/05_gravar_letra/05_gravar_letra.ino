/*
 * Aula 05 - Gravar uma letra (texto) no bloco 4 de uma tag MIFARE Classic 1K
 *
 * Como usar:
 *   1. Abra o Monitor Serial em 9600 baud com final de linha "Nova linha".
 *   2. Digite a letra e tecle Enter.
 *   3. Aproxime a tag da leitora 1 e segure até a confirmação.
 *
 * Ligações: iguais às da aula 04.
 */

#include <SPI.h>
#include <MFRC522.h>

const byte PINO_SS = 10;
const byte PINO_RST = 9;
const byte BLOCO_LETRA = 4;  // primeiro bloco de dados do setor 1 (NUNCA usar 3, 7, 11...)

MFRC522 leitora(PINO_SS, PINO_RST);
MFRC522::MIFARE_Key chave;

String letraParaGravar = "";

// Autentica no setor do bloco da letra usando a chave A (padrão de fábrica)
bool autenticar() {
  MFRC522::StatusCode status = leitora.PCD_Authenticate(
      MFRC522::PICC_CMD_MF_AUTH_KEY_A, BLOCO_LETRA, &chave, &(leitora.uid));
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Falha na autenticacao: ");
    Serial.println(leitora.GetStatusCodeName(status));
    return false;
  }
  return true;
}

// Grava o texto no bloco, completando com zeros até 16 bytes
bool gravarLetra(const String &texto) {
  byte dados[16] = {0};
  for (byte i = 0; i < texto.length() && i < 16; i++) {
    dados[i] = (byte)texto[i];
  }
  MFRC522::StatusCode status = leitora.MIFARE_Write(BLOCO_LETRA, dados, 16);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Falha na gravacao: ");
    Serial.println(leitora.GetStatusCodeName(status));
    return false;
  }
  return true;
}

// Lê o bloco e devolve o texto (até o primeiro byte zero)
bool lerLetra(String &texto) {
  byte buffer[18];               // 16 bytes de dados + 2 de verificação (CRC)
  byte tamanho = sizeof(buffer);
  MFRC522::StatusCode status = leitora.MIFARE_Read(BLOCO_LETRA, buffer, &tamanho);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Falha na leitura: ");
    Serial.println(leitora.GetStatusCodeName(status));
    return false;
  }
  texto = "";
  for (byte i = 0; i < 16 && buffer[i] != 0; i++) {
    texto += (char)buffer[i];
  }
  return true;
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  leitora.PCD_Init();

  for (byte i = 0; i < 6; i++) {
    chave.keyByte[i] = 0xFF;     // chave padrão de fábrica: FF FF FF FF FF FF
  }

  Serial.print("Leitora 1 - ");
  leitora.PCD_DumpVersionToSerial();
  Serial.println("Digite a letra a gravar e tecle Enter:");
}

void loop() {
  // 1) Esperando a pessoa digitar a letra
  if (letraParaGravar.length() == 0) {
    if (Serial.available()) {
      letraParaGravar = Serial.readStringUntil('\n');
      letraParaGravar.trim();    // remove espaços e '\r'
      if (letraParaGravar.length() > 16) {
        Serial.println("Texto grande demais (maximo 16 bytes). Tente de novo:");
        letraParaGravar = "";
      } else if (letraParaGravar.length() > 0) {
        Serial.print("Vou gravar \"");
        Serial.print(letraParaGravar);
        Serial.print("\" (");
        Serial.print(letraParaGravar.length());
        Serial.println(" byte(s)). Aproxime a tag...");
      }
    }
    return;
  }

  // 2) Esperando a tag
  if (!leitora.PICC_IsNewCardPresent() || !leitora.PICC_ReadCardSerial()) {
    return;
  }

  // 3) Autenticar, gravar e conferir
  String lida;
  if (autenticar() && gravarLetra(letraParaGravar) && lerLetra(lida)) {
    if (lida == letraParaGravar) {
      Serial.print("OK! A tag agora contem: \"");
      Serial.print(lida);
      Serial.println("\". Cole a etiqueta nela.");
      letraParaGravar = "";      // pronto para a próxima
      Serial.println();
      Serial.println("Digite a proxima letra:");
    } else {
      Serial.println("Gravou, mas a leitura nao confere. Tente de novo.");
    }
  } else {
    Serial.println("Nao deu certo. Segure a tag parada e tente de novo.");
  }

  leitora.PICC_HaltA();       // encerra a conversa com a tag
  leitora.PCD_StopCrypto1();  // encerra a comunicação criptografada (obrigatório após autenticar)
}
