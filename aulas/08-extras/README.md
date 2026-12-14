# Aula 08: Extras (opcional)

Ideias para continuar depois do desafio. Escolha as que mais te interessarem.

## 1. Som com buzzer
Ligue um **buzzer ativo de 3,3 V** entre um pino livre e o GND. Depois de retirar os botões
da aula 03, o **GPIO 15** fica livre (evite o GPIO 12, que é um pino de boot) (confira no [mapa de pinos](../../docs/pinagem.md)).
- Bip curto quando a letra estiver certa
- Bip grave/duplo quando estiver errada
- Melodia ao completar a palavra (com buzzer **passivo** e a função `tone()`)

## 2. Cores com brilho (PWM)
No ESP32, **todos** os pinos de saída aceitam `analogWrite(pino, 0..255)`.
Use isso para equilibrar o "branco" (por exemplo, azul mais fraco que o verde) ou para
fazer o LED "respirar" enquanto espera uma letra. Por que fica mais fácil do que trocar resistores?

## 3. Wi-Fi e Bluetooth
O ESP32 tem **Wi-Fi e Bluetooth** embutidos. Ideias:
- Uma página web, servida pelo próprio ESP32, que mostra a palavra sendo montada.
- Trocar a palavra-alvo pelo celular, sem regravar o código.

## 4. Várias palavras
- Guarde uma lista de palavras de 3 letras e sorteie uma (`random()`).
- Mostre a palavra sorteada no Monitor Serial e deixe a pessoa montar.

## 5. Menos fios para os LEDs
Cada LED RGB usa 3 pinos (9 no total!). Pesquise sobre LEDs **endereçáveis**
(WS2812 / "NeoPixel"): com **um único pino** é possível controlar dezenas de LEDs.
Que vantagens isso traria para um Alfaba com muitas posições?

## 6. Do protótipo ao Alfaba
Converse com a equipe do laboratório:
- Quantas leitoras tem o Alfaba "de verdade" e como elas estão ligadas?
- Que microcontrolador ele usa? Por quê?
- Como a interferência entre antenas foi resolvida?
- O que você mudaria no Mini Alfaba depois de ver o projeto completo?

## 7. Documente
Escreva um pequeno relatório (pode ser um `RELATORIO.md` neste repositório) com:
fotos, esquema do circuito, dificuldades encontradas e como resolveu.
Documentar é parte do trabalho de pesquisa!
