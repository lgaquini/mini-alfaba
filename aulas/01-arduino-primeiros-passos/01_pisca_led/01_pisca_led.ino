/*
 * Aula 01 - Pisca LED com mensagens no Monitor Serial
 *
 * Circuito: D2 -> resistor 220 ohms -> LED (perna longa) ; LED (perna curta) -> GND
 */

const byte PINO_LED = 2;     // pino onde o LED está ligado
const int TEMPO_MS = 500;    // tempo aceso/apagado em milissegundos

void setup() {
  pinMode(PINO_LED, OUTPUT); // o pino vai FORNECER tensão (saída)
  Serial.begin(9600);        // abre a comunicação com o computador
  Serial.println("Ola! O Arduino ligou.");
}

void loop() {
  digitalWrite(PINO_LED, HIGH);  // 5 V no pino -> LED acende
  Serial.println("LED aceso");
  delay(TEMPO_MS);

  digitalWrite(PINO_LED, LOW);   // 0 V no pino -> LED apaga
  Serial.println("LED apagado");
  delay(TEMPO_MS);
}
