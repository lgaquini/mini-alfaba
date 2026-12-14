/*
 * Aula 07 - DESAFIO FINAL: montar a palavra OLÁ
 *
 * Este é um MODELO. As partes de comunicação com as leitoras já estão prontas
 * (você as estudou nas aulas 04-06). A LÓGICA DO JOGO é com você:
 * procure os comentários "TODO" e complete.
 *
 * Este modelo já compila e roda: no início, os LEDs ficam brancos e nada mais
 * acontece. Vá completando um TODO de cada vez e teste a cada passo!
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

// Acende o LED da posição 'pos' conforme o estado dela.
void mostrarEstado(byte pos) {
  // TODO 1: use um switch em estados[pos] (como na aula 03):
  //   ESPERANDO -> branco, CERTA -> verde, ERRADA -> vermelho
  acenderCor(pos, true, true, true);  // apague esta linha quando fizer o TODO
}

// Animação de vitória.
void comemorar() {
  // TODO 5 (por último): faça os 3 LEDs piscarem em verde algumas vezes.
}

// ----------------- RFID (pronto, não precisa mexer) -----------------

// Procura uma tag perto da leitora. Devolve true se encontrou e leu o UID.
// Usa WakeupA (e não IsNewCardPresent) para encontrar também tags que
// ficaram "dormindo" (HALT) depois de uma leitura.
bool detectarTag(MFRC522 &leitora) {
  byte atqa[2];
  byte tamanho = sizeof(atqa);
  MFRC522::StatusCode status = leitora.PICC_WakeupA(atqa, &tamanho);
  if (status != MFRC522::STATUS_OK && status != MFRC522::STATUS_COLLISION) {
    return false;
  }
  return leitora.PICC_ReadCardSerial();
}

// Devolve true se ainda há uma tag sobre a leitora (sem ler os dados).
bool tagPresente(MFRC522 &leitora) {
  byte atqa[2];
  byte tamanho = sizeof(atqa);
  MFRC522::StatusCode status = leitora.PICC_WakeupA(atqa, &tamanho);
  if (status == MFRC522::STATUS_OK || status == MFRC522::STATUS_COLLISION) {
    leitora.PICC_HaltA();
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

// --------------------- Lógica do jogo (com você!) ---------------------

// Chamada no loop para cada posição. Decide se o estado da posição muda.
void atualizarPosicao(byte pos) {
  MFRC522 &leitora = leitoras[pos];

  if (estados[pos] == ESPERANDO) {
    // TODO 2: a posição está esperando uma letra.
    //   a) Se detectarTag(leitora) for false, não há tag: saia da função (return).
    //   b) Descubra a letra com letraDaTag(leitora) e depois chame leitora.PICC_HaltA().
    //   c) Compare a letra com PALAVRA[pos]:
    //      igual -> estados[pos] = CERTA ; diferente -> estados[pos] = ERRADA
    //      (uma tag que não está no dicionário devolve "" e cai em ERRADA)
    //   d) Zere falhasSeguidas[pos], mostre no Monitor Serial o que aconteceu
    //      e chame mostrarEstado(pos).

  } else {
    // TODO 3: já existe uma tag (certa ou errada) nesta posição. Ela continua lá?
    //   - Se tagPresente(leitora) for true: zere falhasSeguidas[pos].
    //   - Se for false: some 1 em falhasSeguidas[pos]. Quando chegar a
    //     FALHAS_PARA_REMOCAO, a tag foi retirada: volte o estado para ESPERANDO
    //     e chame mostrarEstado(pos).
    //   Por que não voltamos para ESPERANDO na primeira falha? (Pense e anote!)
  }
}

// Devolve true se as 3 posições estão CERTA.
bool todasCertas() {
  // TODO 4: percorra estados[] com um for. Se algum não for CERTA, devolva false.
  return false;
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
    // Usamos palavraCompleta para comemorar UMA vez só (e não a cada loop)
    if (!palavraCompleta) {
      palavraCompleta = true;
      Serial.println("*** PARABENS! Voce montou OLA! ***");
      comemorar();
    }
  } else {
    palavraCompleta = false;
  }
}
