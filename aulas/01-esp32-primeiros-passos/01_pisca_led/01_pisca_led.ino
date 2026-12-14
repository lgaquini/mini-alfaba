/*
 * Aula 01 - Pisca LED com mensagens no Monitor Serial
 *
 * Circuito: GPIO 32 -> resistor 100 ohms -> LED (perna longa) ; LED (perna curta) -> GND
 */

const byte PINO_LED = 32;    // pino (GPIO) onde o LED está ligado
const int TEMPO_MS = 500;    // tempo aceso/apagado em milissegundos

void setup() {
  pinMode(PINO_LED, OUTPUT); // o pino vai FORNECER tensão (saída)
  Serial.begin(115200);        // abre a comunicação com o computador
  Serial.println("Ola! O ESP32 ligou.");
}

void loop() {
  digitalWrite(PINO_LED, HIGH);  // 3,3 V no pino -> LED acende
  Serial.println("LED aceso");
  delay(TEMPO_MS);

  digitalWrite(PINO_LED, LOW);   // 0 V no pino -> LED apaga
  Serial.println("LED apagado");
  delay(TEMPO_MS);
}
