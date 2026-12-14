# Aula 02: LED RGB

## Objetivos
- Entender o LED RGB (três LEDs num só)
- Descobrir a ordem das pernas do seu LED
- Criar cores combinando vermelho, verde e azul
- Escrever **funções** para deixar o código organizado

## 1. Como funciona

Um LED RGB tem **três LEDs** (vermelho, verde e azul) dentro do mesmo encapsulamento.
No tipo **cátodo comum**, os três compartilham o terminal negativo (a perna **mais longa**).

```
         ┌───────┐
         │  R G B│      perna longa = GND (comum)
         └┬──┬─┬┬┘
          R GND G B     (ordem mais comum, mas CONFIRME!)
```

Cada cor precisa do **seu próprio resistor**: são três LEDs independentes.

## 2. Misturando cores (síntese aditiva)

| Vermelho | Verde | Azul | Resultado |
|:-:|:-:|:-:|---|
| ✅ | ✅ | ✅ | ⚪ **Branco**: esperando letra |
| ❌ | ✅ | ❌ | 🟢 **Verde**: letra certa |
| ✅ | ❌ | ❌ | 🔴 **Vermelho**: letra errada |
| ✅ | ✅ | ❌ | 🟡 Amarelo |
| ❌ | ✅ | ✅ | 🩵 Ciano |
| ✅ | ❌ | ✅ | 🟣 Magenta |

## 3. Montagem: LED 1 (posição "O")

```
 D2 ── 220 Ω ── R
 D3 ── 220 Ω ── G       LED RGB 1
 D4 ── 220 Ω ── B
 GND ────────── perna longa
```

**Pergunta:** por que cada cor usa um resistor separado, e não um só no GND?
(Dica: o que acontece com a corrente quando duas cores acendem juntas?)

## 4. Código

[`02_led_rgb/02_led_rgb.ino`](02_led_rgb/02_led_rgb.ino): primeiro testa cada
cor sozinha (para você conferir a ordem das pernas) e depois alterna entre
branco, verde e vermelho, que são os estados do projeto.

Se a cor que aparece não bate com a mensagem no Monitor Serial, **troque os
números dos pinos nas constantes**, não os fios.

### O que é uma função?

```cpp
void acenderCor(bool r, bool g, bool b) {
  digitalWrite(PINO_R, r);
  digitalWrite(PINO_G, g);
  digitalWrite(PINO_B, b);
}
```

Em vez de repetir três `digitalWrite` toda vez, damos um **nome** a esse
pedaço de código e o chamamos com `acenderCor(HIGH, LOW, LOW)`. Isso deixa o
programa mais fácil de ler e de corrigir.

## ⚠️ E se o meu LED for ânodo comum?

No ânodo comum a perna longa vai no **5 V** e a lógica inverte: `LOW` acende,
`HIGH` apaga. No código, mude `const bool CATODO_COMUM = true;` para `false`.

## 5. Monte os outros dois LEDs

Repita a montagem para os LEDs 2 e 3 (veja o [mapa de pinos](../../docs/pinagem.md)):

| LED | R | G | B |
|-----|---|---|---|
| 1 | D2 | D3 | D4 |
| 2 | D5 | D6 | A0 |
| 3 | A1 | A2 | A3 |

Deixe os três LEDs montados numa ponta da protoboard: **eles ficam no projeto final.**

## 📝 Exercícios
1. Faça o LED mostrar todas as 7 cores da tabela, uma por segundo.
2. Crie as funções `branco()`, `verde()` e `vermelho()` que chamam `acenderCor`.
3. Altere o programa para controlar os **3 LEDs**. Dica: use um *array*
   `const byte PINOS[3][3] = {{2,3,4},{5,6,A0},{A1,A2,A3}};` e uma função
   `acenderCor(byte led, bool r, bool g, bool b)`.
4. O "branco" ficou azulado ou rosado? Experimente trocar o resistor do azul
   por um de valor maior e observe. Por que isso acontece?

## ✅ Checklist
- [ ] Descobri a ordem das pernas do LED RGB
- [ ] Gerei branco, verde e vermelho
- [ ] Os 3 LEDs RGB estão montados e testados
