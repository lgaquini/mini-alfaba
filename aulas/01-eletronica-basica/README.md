# Aula 01: Eletrônica básica

## Objetivos
- Entender tensão, corrente e resistência
- Usar a Lei de Ohm para calcular um resistor
- Usar a protoboard
- Medir com o multímetro
- Acender um LED **sem programação**

## 1. Os três conceitos fundamentais

Uma analogia útil é a da **água num cano**:

| Grandeza | Símbolo | Unidade | Analogia |
|----------|---------|---------|----------|
| Tensão | V | volt (V) | A pressão que empurra a água |
| Corrente | I | ampère (A) | Quanta água passa por segundo |
| Resistência | R | ohm (Ω) | O quanto o cano é estreito |

**Lei de Ohm:**

```
V = R × I        →        I = V / R        →        R = V / I
```

## 2. O LED

LED = *Light Emitting Diode* (diodo emissor de luz).

- Só conduz corrente **num sentido**: do ânodo (+, **perna longa**) para o cátodo (−, perna curta, lado chanfrado).
- Tem uma **queda de tensão** (V<sub>LED</sub>): ~2 V para vermelho, ~3 V para verde e azul.
- **Precisa de um resistor em série**, senão a corrente fica alta demais e ele queima.

### Calculando o resistor

Para um LED vermelho ligado em 5 V, queremos ~15 mA (0,015 A):

```
R = (V_fonte − V_LED) / I = (5 − 2) / 0,015 = 200 Ω
```

200 Ω não é um valor comercial, então usamos o mais próximo **acima**: **220 Ω**.

## 3. Lendo resistores (código de cores)

220 Ω = **vermelho, vermelho, marrom** (2, 2, ×10) + faixa de tolerância (dourado).
10 kΩ = **marrom, preto, laranja** (1, 0, ×1000).

Na dúvida, **meça com o multímetro** (escala Ω).

## 4. A protoboard

```
 + ─────────────────────────────  ← trilha de alimentação (horizontal, toda ligada)
 − ─────────────────────────────
   a b c d e   f g h i j
 1 ● ● ● ● ●   ● ● ● ● ●        ← cada "meia-fileira" de 5 furos (a–e) é ligada entre si
 2 ● ● ● ● ●   ● ● ● ● ●           a divisória central separa a–e de f–j
 3 ● ● ● ● ●   ● ● ● ● ●
```

> ⚠️ Em algumas protoboards grandes, a trilha de alimentação é **cortada no meio**.
> Teste com o multímetro (continuidade) antes de confiar!

## 5. Prática: acender um LED sem programar

Usaremos o Arduino **apenas como fonte de 5 V** (ainda sem código).

```
 Arduino 5V ──── resistor 220 Ω ──── perna longa do LED
                                     perna curta do LED ──── Arduino GND
```

1. Monte com o USB desconectado.
2. Conecte o USB. O LED acende?
3. Inverta o LED. O que acontece? Por quê?

## 6. Prática: medindo com o multímetro

1. **Resistência:** meça um resistor de 220 Ω e um de 10 kΩ (fora do circuito!).
2. **Tensão:** com o circuito ligado, meça
   - entre 5V e GND do Arduino,
   - nos terminais do resistor,
   - nos terminais do LED.

   A soma das duas últimas dá (aproximadamente) a primeira? Isso é a **Lei das Malhas de Kirchhoff**.
3. **Corrente (opcional, com supervisão):** coloque o multímetro em série (escala mA)
   e compare com o valor calculado.

> ⚠️ Nunca meça corrente com as pontas em paralelo com a fonte: é um curto!

## 📝 Exercícios
1. Calcule o resistor para um LED **verde** (V<sub>LED</sub> = 3 V) a 10 mA em 5 V.
2. O que aconteceria com um resistor de 10 kΩ no lugar de 220 Ω? Teste e explique.
3. Por que não podemos ligar o LED direto no 5 V?

## ✅ Checklist
- [ ] Sei explicar V, I e R com minhas palavras
- [ ] Calculei um resistor com a Lei de Ohm
- [ ] Acendi um LED na protoboard
- [ ] Medi tensão e resistência com o multímetro
