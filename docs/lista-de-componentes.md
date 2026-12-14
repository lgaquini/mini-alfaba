# 🧰 Lista de componentes do kit

## Componentes principais

| Qtd | Componente | Para que serve | Usado a partir da aula |
|----:|------------|----------------|:----:|
| 1 | **ESP32 DevKit V1** (ESP32-WROOM-32, 30 pinos) + cabo USB **de dados** | O "cérebro" do projeto | 00 |
| 3 | **Módulo leitor RFID RC522** (13,56 MHz) | Uma leitora por letra da palavra | 04 |
| 10+ | **Tags MIFARE Classic 1K** (cartões, chaveiros ou adesivos) | As "letras" | 04 |
| 3 (+2 reserva) | **LED RGB 5 mm, cátodo comum** | Indicador de estado de cada posição | 02 |

> 💡 Prefira a DevKit **com ESP32-WROOM-32** (não WROVER): na WROVER os GPIO 16 e 17,
> que usamos nas leitoras, ficam ocupados pela memória extra.

## Componentes passivos e de apoio

| Qtd | Componente | Para que serve | Aula |
|----:|------------|----------------|:----:|
| 15 | Resistor 100 Ω (1/4 W) | Limitar a corrente dos LEDs (9 para os RGB + 1 LED comum + reserva) | 01 |
| 2 | Resistor 10 kΩ (1/4 W) | Pull-up da linha de RESET das leitoras (+1 reserva) | 04 |
| 2 | LED comum 5 mm (vermelho) | Primeiros circuitos | 01 |
| 2 | Botão táctil (push button) 6×6 mm | Simular "letra certa/errada" antes do RFID | 03 |
| 3 | Protoboard 830 pontos | Montagem sem solda (a DevKit é larga e as leitoras ocupam bastante espaço) | 01 |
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
| 1 | Buzzer ativo **3,3 V** (ou passivo, para melodias) | Som de acerto/erro |
| 1 | Ferro de solda + estanho | Soldar os pinos das leitoras |


## Letras sugeridas para cadastrar

| Corretas (desafio) | Distratoras (para testar o vermelho) |
|--------------------|--------------------------------------|
| `O`, `L`, `Á`      | `A`, `E`, `U`, `M`, `S`, `B`, `0` (zero, parece O!) |

> 💡 Ter um `A` sem acento e um `0` (zero) entre as distratoras é ótimo para
> discutir que, para o computador, `A` ≠ `Á` e `O` ≠ `0`.
