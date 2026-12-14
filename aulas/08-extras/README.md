# Aula 08: Extras (opcional)

Ideias para continuar depois do desafio. Escolha as que mais te interessarem.

## 1. Som com buzzer
Ligue um **buzzer ativo** entre um pino livre e o GND. Depois de retirar os botões
da aula 03, os pinos **A4** e **A5** ficam livres (confira no [mapa de pinos](../../docs/pinagem.md)).
- Bip curto quando a letra estiver certa
- Bip grave/duplo quando estiver errada
- Melodia ao completar a palavra (com buzzer **passivo** e a função `tone()`)

## 2. Cores com brilho (PWM)
Os pinos D3, D5, D6, D9, D10 e D11 aceitam `analogWrite(pino, 0..255)`.
Pesquise por que só alguns LEDs do projeto poderiam usar PWM e como isso ajudaria a
equilibrar o "branco". Seria preciso reorganizar os pinos?

## 3. Várias palavras
- Guarde uma lista de palavras de 3 letras e sorteie uma (`random()`).
- Mostre a palavra sorteada no Monitor Serial e deixe a pessoa montar.

## 4. Menos fios para os LEDs
Cada LED RGB usa 3 pinos (9 no total!). Pesquise sobre LEDs **endereçáveis**
(WS2812 / "NeoPixel"): com **um único pino** é possível controlar dezenas de LEDs.
Que vantagens isso traria para um Alfaba com muitas posições?

## 5. Do protótipo ao Alfaba
Converse com a equipe do laboratório:
- Quantas leitoras tem o Alfaba "de verdade" e como elas estão ligadas?
- Que microcontrolador ele usa? Por quê?
- Como a interferência entre antenas foi resolvida?
- O que você mudaria no Mini Alfaba depois de ver o projeto completo?

## 6. Documente
Escreva um pequeno relatório (pode ser um `RELATORIO.md` neste repositório) com:
fotos, esquema do circuito, dificuldades encontradas e como resolveu.
Documentar é parte do trabalho de pesquisa!
