/*
 * Aula 03 - Simulador de uma posição do Mini Alfaba com botões
 *
 * Circuito:
 *   LED RGB 1: D2 (R), D3 (G), D4 (B), cada um com resistor de 220 ohms
 *   Botão CERTA:  A4 -> botão -> GND
 *   Botão ERRADA: A5 -> botão -> GND
 *   (pull-up interno do Arduino, sem resistor externo)
 */

const byte PINO_R = 2;
const byte PINO_G = 3;
const byte PINO_B = 4;
const byte BOTAO_CERTA = A4;
const byte BOTAO_ERRADA = A5;

enum Estado { ESPERANDO, CERTA, ERRADA };
Estado estadoAtual = ESPERANDO;
Estado estadoAnterior = ESPERANDO;

void acenderCor(bool r, bool g, bool b) {
  digitalWrite(PINO_R, r);
  digitalWrite(PINO_G, g);
  digitalWrite(PINO_B, b);
}

void mostrarEstado(Estado e) {
  switch (e) {
    case ESPERANDO:
      acenderCor(true, true, true);    // branco
      Serial.println("Esperando letra...");
      break;
    case CERTA:
      acenderCor(false, true, false);  // verde
      Serial.println("Letra CERTA!");
      break;
    case ERRADA:
      acenderCor(true, false, false);  // vermelho
      Serial.println("Letra ERRADA!");
      break;
  }
}

void setup() {
  pinMode(PINO_R, OUTPUT);
  pinMode(PINO_G, OUTPUT);
  pinMode(PINO_B, OUTPUT);
  pinMode(BOTAO_CERTA, INPUT_PULLUP);
  pinMode(BOTAO_ERRADA, INPUT_PULLUP);
  Serial.begin(9600);
  mostrarEstado(estadoAtual);
}

void loop() {
  // Lembre: com pull-up, apertado = LOW
  bool certaApertado = (digitalRead(BOTAO_CERTA) == LOW);
  bool erradaApertado = (digitalRead(BOTAO_ERRADA) == LOW);

  // Decide o estado a partir das entradas
  if (certaApertado) {
    estadoAtual = CERTA;
  } else if (erradaApertado) {
    estadoAtual = ERRADA;
  } else {
    estadoAtual = ESPERANDO;
  }

  // Só atualiza LED e mensagem quando o estado MUDA
  if (estadoAtual != estadoAnterior) {
    mostrarEstado(estadoAtual);
    estadoAnterior = estadoAtual;
  }

  delay(20); // pequena pausa: evita leituras "tremidas" do botão (bounce)
}
