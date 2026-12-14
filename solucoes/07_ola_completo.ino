/*
 * GABARITO - Aula 07 - Desafio final: montar a palavra OLÁ
 *
 * Só abra depois de tentar o modelo em aulas/07-desafio-ola/ !
 *
 * Cada posição (leitora + LED RGB) tem 3 estados:
 *   ESPERANDO (branco) -> nenhuma tag sobre a leitora
 *   CERTA     (verde)  -> tag cuja letra (no DICIONARIO) é a esperada para esta posição
 *   ERRADA    (vermelho) -> tag com outra letra, ou que não está no DICIONARIO
 * Quando as 3 posições ficam CERTA, os LEDs comemoram.
 * Ao retirar uma tag, a posição volta para ESPERANDO.
 */

#include <SPI.h>
#include <MFRC522.h>

// ------------------------- Configuração -------------------------
const byte NUM_LEITORAS = 3;
const byte PINO_RST = 22;
const byte PINOS_SS[NUM_LEITORAS] = {5, 17, 16};
const byte PINOS_LED[NUM_LEITORAS][3] = {   // {R, G, B}
  {32, 33, 25},
  {26, 27, 14},
  {13, 4, 21}
};
const char *PALAVRA[NUM_LEITORAS] = {"O", "L", "Á"};  // letra esperada em cada posição
const byte FALHAS_PARA_REMOCAO = 3;  // leituras seguidas sem tag para considerar que saiu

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

// --------------------------- Estado ----------------------------
enum Estado { ESPERANDO, CERTA, ERRADA };

MFRC522 leitoras[NUM_LEITORAS];
Estado estados[NUM_LEITORAS];
byte falhasSeguidas[NUM_LEITORAS];
bool palavraCompleta = false;

// ---------------------------- LEDs -----------------------------
void acenderCor(byte pos, bool r, bool g, bool b) {
  digitalWrite(PINOS_LED[pos][0], r);
  digitalWrite(PINOS_LED[pos][1], g);
  digitalWrite(PINOS_LED[pos][2], b);
}

void mostrarEstado(byte pos) {
  switch (estados[pos]) {
    case ESPERANDO: acenderCor(pos, true, true, true);   break;  // branco
    case CERTA:     acenderCor(pos, false, true, false); break;  // verde
    case ERRADA:    acenderCor(pos, true, false, false); break;  // vermelho
  }
}

void comemorar() {
  for (byte vez = 0; vez < 4; vez++) {
    for (byte p = 0; p < NUM_LEITORAS; p++) acenderCor(p, false, false, false);
    delay(150);
    for (byte p = 0; p < NUM_LEITORAS; p++) acenderCor(p, false, true, false);
    delay(150);
  }
}

// ---------------------------- RFID -----------------------------
// Procura uma tag perto da leitora. Usa WakeupA (e não RequestA) para
// encontrar também tags que ficaram "dormindo" (HALT) após uma leitura.
bool detectarTag(MFRC522 &leitora) {
  byte atqa[2];
  byte tamanho = sizeof(atqa);
  MFRC522::StatusCode status = leitora.PICC_WakeupA(atqa, &tamanho);
  if (status != MFRC522::STATUS_OK && status != MFRC522::STATUS_COLLISION) {
    return false;
  }
  return leitora.PICC_ReadCardSerial();
}

// Verifica se ainda há uma tag sobre a leitora, sem ler os dados.
bool tagPresente(MFRC522 &leitora) {
  byte atqa[2];
  byte tamanho = sizeof(atqa);
  MFRC522::StatusCode status = leitora.PICC_WakeupA(atqa, &tamanho);
  if (status == MFRC522::STATUS_OK || status == MFRC522::STATUS_COLLISION) {
    leitora.PICC_HaltA();  // volta a tag para HALT para a próxima verificação
    return true;
  }
  return false;
}

// Transforma o UID lido em texto, no formato "A3 4F 12 9B" (aula 05).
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

// Procura no dicionário a tag que acabou de ser lida.
// Devolve a letra, ou "" se a tag não foi cadastrada.
String letraDaTag(MFRC522 &leitora) {
  String uid = uidParaTexto(leitora.uid);
  for (byte i = 0; i < TAMANHO_DICIONARIO; i++) {
    if (uid == DICIONARIO[i].uid) return DICIONARIO[i].letra;
  }
  return "";
}

// --------------------------- Lógica ----------------------------
void atualizarPosicao(byte pos) {
  MFRC522 &leitora = leitoras[pos];

  if (estados[pos] == ESPERANDO) {
    // Nenhuma tag até agora: chegou alguma?
    if (!detectarTag(leitora)) return;

    String letra = letraDaTag(leitora);
    leitora.PICC_HaltA();

    // Tag fora do dicionário devolve "" e, portanto, é ERRADA
    estados[pos] = (letra == PALAVRA[pos]) ? CERTA : ERRADA;
    falhasSeguidas[pos] = 0;

    Serial.print("Posicao ");
    Serial.print(pos + 1);
    Serial.print(": \"");
    Serial.print(letra.length() > 0 ? letra : "?");
    Serial.println(estados[pos] == CERTA ? "\" -> CERTA" : "\" -> ERRADA");
    mostrarEstado(pos);

  } else {
    // Já há uma tag (certa ou errada): ela continua lá?
    if (tagPresente(leitora)) {
      falhasSeguidas[pos] = 0;
    } else if (++falhasSeguidas[pos] >= FALHAS_PARA_REMOCAO) {
      estados[pos] = ESPERANDO;
      Serial.print("Posicao ");
      Serial.print(pos + 1);
      Serial.println(": tag retirada");
      mostrarEstado(pos);
    }
  }
}

bool todasCertas() {
  for (byte p = 0; p < NUM_LEITORAS; p++) {
    if (estados[p] != CERTA) return false;
  }
  return true;
}

// ------------------------ setup / loop -------------------------
void setup() {
  Serial.begin(115200);
  SPI.begin();

  for (byte p = 0; p < NUM_LEITORAS; p++) {
    for (byte c = 0; c < 3; c++) pinMode(PINOS_LED[p][c], OUTPUT);

    leitoras[p].PCD_Init(PINOS_SS[p], PINO_RST);
    Serial.print("Leitora ");
    Serial.print(p + 1);
    Serial.print(" - ");
    leitoras[p].PCD_DumpVersionToSerial();

    estados[p] = ESPERANDO;
    falhasSeguidas[p] = 0;
    mostrarEstado(p);
  }
  pinMode(PINO_RST, OUTPUT);
  digitalWrite(PINO_RST, HIGH);

  Serial.println("Monte a palavra OLA!");
}

void loop() {
  for (byte p = 0; p < NUM_LEITORAS; p++) {
    atualizarPosicao(p);
  }

  if (todasCertas()) {
    if (!palavraCompleta) {
      palavraCompleta = true;
      Serial.println("*** PARABENS! Voce montou OLA! ***");
      comemorar();
    }
  } else {
    palavraCompleta = false;
  }
}
