# Aula 06: Três leitoras em paralelo

## Objetivos
- Entender como **vários dispositivos dividem o mesmo barramento SPI**
- Ligar as leitoras 2 e 3
- Identificar **qual leitora** leu **qual tag**

## 1. Como 3 leitoras dividem os mesmos fios?

No SPI, SCK, MOSI, MISO e RST são **compartilhados** (as leitoras ficam "em paralelo"
nesses fios). O que diferencia cada leitora é o seu pino **SS** (no RC522, chamado SDA):

```
                 SCK  ──────┬──────────┬──────────┐
                 MOSI ──────┼─┬────────┼─┬────────┼─┐
   ARDUINO       MISO ──────┼─┼─┬──────┼─┼─┬──────┼─┼─┐
                 RST  ──────┼─┼─┼─┬────┼─┼─┼─┬────┼─┼─┼─┐
                            │ │ │ │    │ │ │ │    │ │ │ │
                 SS1 (D10) ─┤LEITORA 1 │ │ │ │    │ │ │ │
                 SS2 (D8)  ────────────┤LEITORA 2 │ │ │ │
                 SS3 (D7)  ───────────────────────┤LEITORA 3
```

- O Arduino coloca **LOW** no SS da leitora com quem quer falar e **HIGH** nos outros.
- As leitoras com SS em HIGH **ignoram** o que passa no barramento e **soltam** o fio MISO
  (ficam em "alta impedância"), para não atrapalhar quem está falando.
- A biblioteca MFRC522 faz essa troca automaticamente: basta criar um objeto por leitora,
  cada um com seu pino SS.

É como uma sala de aula: todos ouvem, mas só responde quem foi chamado pelo nome.

## 2. Relembrando: o pull-up no RST

O resistor de **10 kΩ entre D9 e 5 V** (montado na aula 04) agora segura o RST das
**três** leitoras. Como o RST é compartilhado, um reset reinicia todas ao mesmo tempo,
e é por isso que o código inicia as leitoras em sequência, uma por uma.

## 3. Montagem (desconectado!)

1. **Retire** os fios que ligavam os pinos 11 e 14 do 74HC4050 ao GND.
2. Acrescente:

| De | Para |
|----|------|
| D8 | pino 11 do 74HC4050 |
| D7 | pino 14 do 74HC4050 |
| pino 12 do 74HC4050 | SDA da leitora 2 |
| pino 15 do 74HC4050 | SDA da leitora 3 |

3. Leitoras 2 e 3: ligue **SCK, MOSI, RST, MISO, 3.3V e GND** nos **mesmos pontos** da leitora 1
   (use as fileiras da protoboard para "distribuir" cada sinal).
4. **Posicione as leitoras a pelo menos ~10 cm umas das outras.** As antenas
   interferem entre si se ficarem muito perto.

> 💡 Organização ajuda muito: use cores de fio padronizadas
> (ex.: vermelho = 3,3 V, preto = GND, amarelo = SCK, verde = MOSI, azul = MISO, branco = RST, laranja = SS).

## 4. Código

[`06_tres_leitoras/06_tres_leitoras.ino`](06_tres_leitoras/06_tres_leitoras.ino)

1. No início, o programa mostra a versão de **cada** leitora. As três precisam dar `0x91` ou `0x92`.
   Se uma der `0x00`/`0xFF`, o problema está nas ligações **dela** (provavelmente o SS ou a alimentação).
2. Antes de carregar, **cole o seu `DICIONARIO` da aula 05** no lugar dos exemplos.
3. Aproxime tags em leitoras diferentes: o programa mostra o número da leitora,
   o UID e a letra que ele encontrou no dicionário.

### Novidade no código: arrays

```cpp
const byte PINOS_SS[3] = {10, 8, 7};
MFRC522 leitoras[3];
```

Em vez de três variáveis `leitora1`, `leitora2`, `leitora3`, usamos uma lista
e um `for`. Se amanhã o Mini Alfaba tiver 5 leitoras, mudamos só um número.

## 📝 Exercícios
1. Desligue o fio SS da leitora 2 e veja o que o programa mostra. Religue.
2. Coloque duas leitoras encostadas uma na outra e teste. O que acontece? Por quê?
3. Acenda o LED RGB da posição correspondente (verde) quando uma leitora detectar uma tag.
4. **Pensando no desafio:** como o programa pode saber que uma tag foi **retirada**?

## ✅ Checklist
- [ ] Entendi o papel do SS num barramento compartilhado
- [ ] As 3 leitoras respondem com a versão correta
- [ ] O programa identifica qual leitora leu qual letra
