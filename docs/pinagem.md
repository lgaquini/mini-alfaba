# 📌 Mapa de pinos: circuito final

Este é o circuito completo da aula 07. As aulas anteriores montam **partes**
dele, sempre nos mesmos pinos, então nada precisa ser desmontado de uma aula para a outra.

Placa: **ESP32 DevKit V1** (módulo ESP32-WROOM-32, 30 pinos). Os números abaixo são
os números **GPIO**, que são os mesmos usados no código e impressos na placa
(às vezes como `D32`, `D33`... ou só `32`, `33`...).

## Visão geral

O ESP32 trabalha com **3,3 V**, igual às leitoras RC522: tudo é ligado **direto**,
sem conversor de nível.

```
                         ┌─────────────────────┐
   ESP32 3V3 ──────────► │ 3.3V                │
   ESP32 GND ──────────► │ GND                 │
   GPIO 18 (SCK)  ─────► │ SCK                 │   as 3 leitoras
   GPIO 23 (MOSI) ─────► │ MOSI                │   (fios em paralelo)
   GPIO 19 (MISO) ◄───── │ MISO                │
   GPIO 22 (RST)  ─────► │ RST                 │
                         └─────────────────────┘
   GPIO 5  (SS1) ──────► SDA da leitora 1
   GPIO 17 (SS2) ──────► SDA da leitora 2
   GPIO 16 (SS3) ──────► SDA da leitora 3
```

## ESP32: uso de cada pino

| GPIO | Função | Vai para |
|-----:|--------|----------|
| 32 | LED 1 (posição "O"): vermelho | resistor 100 Ω → perna R do LED 1 |
| 33 | LED 1: verde | resistor 100 Ω → perna G do LED 1 |
| 25 | LED 1: azul | resistor 100 Ω → perna B do LED 1 |
| 26 | LED 2 (posição "L"): vermelho | resistor 100 Ω → R do LED 2 |
| 27 | LED 2: verde | resistor 100 Ω → G do LED 2 |
| 14 | LED 2: azul | resistor 100 Ω → B do LED 2 |
| 13 | LED 3 (posição "Á"): vermelho | resistor 100 Ω → R do LED 3 |
| 4 | LED 3: verde | resistor 100 Ω → G do LED 3 |
| 21 | LED 3: azul | resistor 100 Ω → B do LED 3 |
| 15 | Botão "letra certa" (só na aula 03) | botão → GND |
| 12 | Botão "letra errada" (só na aula 03) | botão → GND |
| 5 | SS da leitora 1 | SDA da leitora 1 |
| 17 | SS da leitora 2 | SDA da leitora 2 |
| 16 | SS da leitora 3 | SDA da leitora 3 |
| 18 | SCK (SPI) | SCK das 3 leitoras |
| 23 | MOSI (SPI) | MOSI das 3 leitoras |
| 19 | MISO (SPI) | MISO das 3 leitoras |
| 22 | RST (comum às 3 leitoras) | RST das 3 leitoras **e** resistor 10 kΩ para 3,3 V |
| 3V3 | Alimentação 3,3 V | pino 3.3V das 3 leitoras, resistor de pull-up 10 kΩ |
| GND | Terra | GND comum de tudo |
| 2 | LED azul da própria placa | (não usar no circuito) |

### Pinos que **não** usamos, e por quê

| GPIO | Motivo |
|------|--------|
| 6 a 11 | Ligados à memória flash da placa (nem aparecem na DevKit de 30 pinos) |
| 34, 35, 36 (VP), 39 (VN) | Só funcionam como **entrada** e não têm pull-up interno |
| 0 | É o botão **BOOT** da placa |
| 1, 3 (TX0, RX0) | Usados pelo USB / Monitor Serial |
| 2 | LED da placa; também participa do modo de gravação |

> ⚠️ **GPIO 12 e 15** também são lidos pelo ESP32 no instante em que ele liga
> ("pinos de boot"). Com um botão para o GND eles são seguros, mas **nunca ligue um
> resistor de pull-up externo no GPIO 12**: com ele em HIGH no boot, a placa não liga.

> ⚠️ Os pinos do ESP32 **não aceitam 5 V**. O pino **VIN** (ou 5V) da placa tem 5 V
> vindos do USB: nunca ligue ele em um GPIO nem nas leitoras.

## Módulo RC522: pinagem (de cada leitora)

| Pino do RC522 | Liga em |
|---------------|---------|
| SDA (é o SS!) | GPIO 5 (leitora 1), GPIO 17 (leitora 2) ou GPIO 16 (leitora 3) |
| SCK | GPIO 18 |
| MOSI | GPIO 23 |
| MISO | GPIO 19 |
| IRQ | **não ligar** |
| GND | GND |
| RST | GPIO 22 |
| 3.3V | 3V3 do ESP32 (**nunca no VIN/5V!**) |

## LED RGB cátodo comum

```
   R   GND  G   B        A perna mais longa é o GND (cátodo comum).
   │    │   │   │        Ordem mais comum: R, GND, G, B. Confirme
   │    │   │   │        testando (aula 02), pois varia entre fabricantes.
```

## Dica de montagem

A DevKit é **larga**: numa protoboard de 830 pontos ela cobre quase todos os furos
e sobra só uma fileira de cada lado. Duas saídas comuns:

- encaixar a placa **entre duas protoboards** colocadas lado a lado (uma fileira de
  pinos em cada uma); ou
- deixar a placa fora da protoboard e ligar com jumpers **macho-fêmea**.
