# 🧰 Lista de componentes do kit

## Componentes principais

| Qtd | Componente | Para que serve | Usado a partir da aula |
|----:|------------|----------------|:----:|
| 1 | **Arduino Uno R3** (original ou compatível) + cabo USB | O "cérebro" do projeto | 01 |
| 3 | **Módulo leitor RFID RC522** (13,56 MHz) | Uma leitora por letra da palavra | 04 |
| 10+ | **Tags MIFARE Classic 1K** (cartões, chaveiros ou adesivos) | As "letras" | 04 |
| 3 (+2 reserva) | **LED RGB 5 mm, cátodo comum** | Indicador de estado de cada posição | 02 |
| 1 | **CI 74HC4050** (encapsulamento DIP-16) | Converte os sinais de 5 V do Arduino para 3,3 V das leitoras | 04 |
| 1 | **Módulo regulador AMS1117 3,3 V** | Fornece 3,3 V com corrente suficiente para as 3 leitoras | 04 |
## Componentes passivos e de apoio

| Qtd | Componente | Para que serve | Aula |
|----:|------------|----------------|:----:|
| 15 | Resistor 220 Ω (1/4 W) | Limitar a corrente dos LEDs (9 para os RGB + 1 LED comum + reserva) | 01 |
| 2 | Resistor 10 kΩ (1/4 W) | Pull-up da linha de RESET das leitoras (+1 reserva) | 04 |
| 1 | Capacitor cerâmico 100 nF | Desacoplamento da alimentação do 74HC4050 | 04 |
| 2 | LED comum 5 mm (vermelho) | Primeiros circuitos | 01 |
| 2 | Botão táctil (push button) 6×6 mm | Simular "letra certa/errada" antes do RFID | 03 |
| 2 | Protoboard 830 pontos | Montagem sem solda (as leitoras ocupam bastante espaço) | 01 |
| 40 | Jumpers macho-macho | Ligações na protoboard | 01 |
| 40 | Jumpers macho-fêmea | Ligar as leitoras RC522 à protoboard | 04 |
| 1 | Multímetro digital | Medir tensão, corrente e resistência; achar defeitos | 04 |
## Para as tags e a montagem final

| Qtd | Item | Observação |
|----:|------|------------|
| 1 | Etiquetas adesivas ou fita crepe + caneta permanente | Escrever a letra em cada tag depois de cadastrada |
| 1 | Base de papelão, MDF ou acrílico (~35 × 12 cm) | Fixar as 3 leitoras lado a lado, **com ~10 cm de distância entre elas** |
| 1 | Pacote de abraçadeiras ou fita dupla face | Prender leitoras e protoboard na base |

## Opcional (aula 08, extras)

| Qtd | Item | Para que serve |
|----:|------|----------------|
| 1 | Buzzer ativo 5 V | Som de acerto/erro |
| 1 | Ferro de solda + estanho | Soldar os pinos das leitoras (ver abaixo) |

---

## ⚠️ Antes de entregar o kit: verificações

1. **Pinos das leitoras RC522:** quase sempre vêm **soltos** (sem solda). Você pode
   - soldar antes de entregar o kit (mais rápido para ela), **ou**
   - transformar isso numa mini-aula de solda (recomendado se o lab tiver estação de solda e supervisão).
   Solde a barra de pinos **retos** no lado oposto à antena.
2. **Tipo do LED RGB:** confirme que é **cátodo comum** (perna mais longa vai no GND).
   O código do repositório assume cátodo comum. Se só houver ânodo comum, veja a
   observação na [aula 02](../aulas/02-led-rgb/).
3. **Tags:** confirme que são **MIFARE Classic 1K (13,56 MHz)**. Tags de 125 kHz
   (as do tipo EM4100, comuns em controle de acesso) **não funcionam** com o RC522.
   Cada módulo RC522 costuma vir com 1 cartão + 1 chaveiro: com 3 módulos já são 6 tags.
   Compre mais algumas (adesivos são baratos) para ter letras "erradas" para testar.
4. **Teste rápido:** antes de montar o kit, rode o sketch da [aula 04](../aulas/04-rfid-uma-leitora/)
   em cada leitora para não entregar um módulo com defeito.

## Letras sugeridas para cadastrar

| Corretas (desafio) | Distratoras (para testar o vermelho) |
|--------------------|--------------------------------------|
| `O`, `L`, `Á`      | `A`, `E`, `U`, `M`, `S`, `B`, `0` (zero, parece O!) |

> 💡 Ter um `A` sem acento e um `0` (zero) entre as distratoras é ótimo para
> discutir que, para o computador, `A` ≠ `Á` e `O` ≠ `0`.

## Sobre a escolha do 74HC4050 (nota para a orientadora)

O RC522 trabalha com **3,3 V** e o Arduino Uno com **5 V**. Muitos tutoriais
ligam os dois diretamente e funciona na prática, mas fica **fora da
especificação** do chip MFRC522 e pode reduzir a vida útil das leitoras.
O 74HC4050 alimentado em 3,3 V aceita 5 V nas entradas e tem exatamente
os **6 canais** necessários (SCK, MOSI, RST e os 3 SS). O MISO (leitora → Arduino)
vai direto: 3,3 V já é lido como nível alto pelo Uno.

Se preferir simplificar, dá para ligar direto e pular o CI, mas o repositório
segue o caminho "certo", porque níveis lógicos são um conceito importante.
