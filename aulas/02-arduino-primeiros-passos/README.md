# Aula 02: Primeiros passos com o Arduino

## Objetivos
- Entender a estrutura de um sketch (`setup` e `loop`)
- Controlar um pino de saída com `digitalWrite`
- Enviar mensagens para o computador com o Monitor Serial

## 1. Anatomia de um sketch

```cpp
void setup() {
  // roda UMA vez, quando a placa liga ou é resetada
}

void loop() {
  // roda PARA SEMPRE, repetindo
}
```

| Função | O que faz |
|--------|-----------|
| `pinMode(pino, OUTPUT)` | Configura o pino como saída |
| `digitalWrite(pino, HIGH)` | Coloca 5 V no pino |
| `digitalWrite(pino, LOW)` | Coloca 0 V no pino |
| `delay(ms)` | Espera `ms` milissegundos (1000 ms = 1 s) |
| `Serial.begin(9600)` | Inicia a comunicação com o computador |
| `Serial.println("texto")` | Envia um texto e pula linha |

## 2. Montagem

Agora o LED será controlado pelo **pino D2** (o mesmo que, no projeto final,
controla o vermelho do LED 1):

```
 Arduino D2 ──── resistor 220 Ω ──── perna longa do LED
                                     perna curta do LED ──── GND
```

## 3. Código

Abra [`02_pisca_led/02_pisca_led.ino`](02_pisca_led/02_pisca_led.ino), carregue
na placa e abra o **Monitor Serial** (ícone de lupa, canto superior direito) em **9600 baud**.

## 4. Entendendo o código

- Por que o número do pino está numa **constante** (`const byte PINO_LED = 2;`)?
  Porque, se você mudar o LED de lugar, altera só uma linha.
- O que `Serial.println` tem a ver com eletrônica? **Tudo!** É a sua principal
  ferramenta para descobrir o que o programa está fazendo (depuração).

## 📝 Exercícios
1. Faça o LED piscar mais rápido (100 ms ligado, 100 ms desligado).
2. Faça o LED piscar **SOS** em código Morse (· · · — — — · · ·).
3. Crie uma variável `contador` que aumenta a cada piscada e mostre o valor no Monitor Serial.
4. **Desafio:** pisque o LED 5 vezes e depois deixe ele aceso para sempre.
   (Dica: use um `for` no `setup`.)

## 💡 Para praticar em casa
O simulador on-line **Wokwi** (<https://wokwi.com>) simula Arduino Uno, LEDs, LEDs RGB
e botões: dá para refazer as aulas 02 a 04 sem o kit.

## ✅ Checklist
- [ ] Entendi a diferença entre `setup` e `loop`
- [ ] Controlei um LED pelo código
- [ ] Vi mensagens no Monitor Serial
