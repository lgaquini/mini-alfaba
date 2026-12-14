/*
 * Aula 02 - LED RGB
 *
 * Circuito (LED RGB cátodo comum, posição 1):
 *   GPIO 32 -> 100 ohms -> R
 *   GPIO 33 -> 100 ohms -> G
 *   GPIO 25 -> 100 ohms -> B
 *   perna longa -> GND
 */

const byte PINO_R = 32;
const byte PINO_G = 33;
const byte PINO_B = 25;

// Mude para false se o seu LED for ânodo comum (perna longa no 3V3).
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
  Serial.begin(115200);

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
