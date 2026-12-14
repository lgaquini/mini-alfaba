/*
 * Aula 02 - LED RGB
 *
 * Circuito (LED RGB cátodo comum, posição 1):
 *   D2 -> 220 ohms -> R
 *   D3 -> 220 ohms -> G
 *   D4 -> 220 ohms -> B
 *   perna longa -> GND
 */

const byte PINO_R = 2;
const byte PINO_G = 3;
const byte PINO_B = 4;

// Mude para false se o seu LED for ânodo comum (perna longa no 5V).
const bool CATODO_COMUM = true;

// Acende cada cor conforme os parâmetros (true = acesa, false = apagada).
void acenderCor(bool r, bool g, bool b) {
  if (!CATODO_COMUM) {   // no ânodo comum a lógica é invertida
    r = !r;
    g = !g;
    b = !b;
  }
  digitalWrite(PINO_R, r);
  digitalWrite(PINO_G, g);
  digitalWrite(PINO_B, b);
}

void setup() {
  pinMode(PINO_R, OUTPUT);
  pinMode(PINO_G, OUTPUT);
  pinMode(PINO_B, OUTPUT);
  Serial.begin(9600);

  // Teste de pernas: cada cor sozinha. Confira se bate com a mensagem!
  Serial.println("Teste: so VERMELHO");
  acenderCor(true, false, false);
  delay(1500);
  Serial.println("Teste: so VERDE");
  acenderCor(false, true, false);
  delay(1500);
  Serial.println("Teste: so AZUL");
  acenderCor(false, false, true);
  delay(1500);
  Serial.println("Agora alternando os estados do projeto...");
}

void loop() {
  Serial.println("BRANCO   -> esperando letra");
  acenderCor(true, true, true);
  delay(1500);

  Serial.println("VERDE    -> letra certa");
  acenderCor(false, true, false);
  delay(1500);

  Serial.println("VERMELHO -> letra errada");
  acenderCor(true, false, false);
  delay(1500);
}
