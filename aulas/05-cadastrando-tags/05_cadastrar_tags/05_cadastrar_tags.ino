/*
 * Aula 05 - Cadastrar as tags num dicionário (UID -> letra)
 *
 * A tag não guarda letra nenhuma: ela só tem o seu UID (número de fábrica).
 * Quem sabe que "a tag A3 4F 12 9B é a letra O" é o PROGRAMA, através do DICIONARIO.
 *
 * Como cadastrar:
 *   1. Carregue o código e abra o Monitor Serial em 115200 baud.
 *   2. Aproxime uma tag. Se ela não estiver no dicionário, o programa mostra
 *      uma linha pronta, por exemplo:   {"A3 4F 12 9B", "?"},
 *   3. Copie a linha para dentro do DICIONARIO (abaixo), troque o "?" pela letra
 *      e carregue o código de novo.
 *   4. Aproxime a tag outra vez: agora deve aparecer a letra.
 *
 * Ligações: iguais às da aula 04.
 */

#include <SPI.h>
#include <MFRC522.h>

const byte PINO_SS = 5;
const byte PINO_RST = 22;

MFRC522 leitora(PINO_SS, PINO_RST);

// ------------------------- O dicionário -------------------------
// Cada linha liga um UID (escrito como aparece no Monitor Serial) a uma letra.
// As linhas abaixo são EXEMPLOS: troque pelos UIDs das SUAS tags.
struct Cadastro {
  const char *uid;
  const char *letra;
};

const Cadastro DICIONARIO[] = {
  {"00 00 00 01", "O"},
  {"00 00 00 02", "L"},
  {"00 00 00 03", "Á"},
  // {"A3 4F 12 9B", "A"},   <- cole aqui as linhas que o programa mostrar
};
const byte TAMANHO_DICIONARIO = sizeof(DICIONARIO) / sizeof(DICIONARIO[0]);

// Transforma o UID lido em texto, no formato "A3 4F 12 9B"
String uidParaTexto(const MFRC522::Uid &uid) {
  String texto = "";
  for (byte i = 0; i < uid.size; i++) {
    if (i > 0) texto += ' ';
    if (uid.uidByte[i] < 0x10) texto += '0';   // 0x0A vira "0A", e não "A"
    texto += String(uid.uidByte[i], HEX);
  }
  texto.toUpperCase();
  return texto;
}

// Procura o UID no dicionário. Devolve a letra, ou "" se a tag não foi cadastrada.
String buscarLetra(const String &uid) {
  for (byte i = 0; i < TAMANHO_DICIONARIO; i++) {
    if (uid == DICIONARIO[i].uid) {
      return DICIONARIO[i].letra;
    }
  }
  return "";
}

void setup() {
  Serial.begin(115200);
  SPI.begin();
  leitora.PCD_Init();

  Serial.print("Leitora 1 - ");
  leitora.PCD_DumpVersionToSerial();
  Serial.print("Tags no dicionario: ");
  Serial.println(TAMANHO_DICIONARIO);
  Serial.println("Aproxime uma tag...");
}

void loop() {
  if (!leitora.PICC_IsNewCardPresent() || !leitora.PICC_ReadCardSerial()) {
    return;
  }

  String uid = uidParaTexto(leitora.uid);
  String letra = buscarLetra(uid);

  Serial.print("UID ");
  Serial.print(uid);
  if (letra.length() > 0) {
    Serial.print(" -> letra \"");
    Serial.print(letra);
    Serial.println("\"");
  } else {
    Serial.println(" -> tag NAO cadastrada. Copie a linha abaixo para o DICIONARIO e troque o ?:");
    Serial.print("  {\"");
    Serial.print(uid);
    Serial.println("\", \"?\"},");
  }
  Serial.println();

  leitora.PICC_HaltA();  // manda a tag "dormir" para não ser lida de novo sem parar
}
