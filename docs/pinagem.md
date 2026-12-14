# 📌 Mapa de pinos: circuito final

Este é o circuito completo da aula 08. As aulas anteriores montam **partes**
dele, sempre nos mesmos pinos, então nada precisa ser desmontado de uma aula para a outra.

## Visão geral

```
                 ┌──────────────┐
  Arduino 5V ───►│ AMS1117 3,3V │───► trilha 3,3 V (leitoras + 74HC4050)
  Arduino GND ──►│              │───► GND comum
                 └──────────────┘

  Arduino D13 (SCK)  ─┐
  Arduino D11 (MOSI) ─┤
  Arduino D9  (RST)  ─┤   ┌──────────┐   SCK  → as 3 leitoras
  Arduino D10 (SS1)  ─┼──►│ 74HC4050 │──►MOSI → as 3 leitoras
  Arduino D8  (SS2)  ─┤   │ (em 3,3V)│   RST  → as 3 leitoras
  Arduino D7  (SS3)  ─┘   └──────────┘   SS1→SDA leitora 1 | SS2→SDA leitora 2 | SS3→SDA leitora 3

  Arduino D12 (MISO) ◄──────────────────  MISO das 3 leitoras (ligação direta)
```

## Arduino Uno: uso de cada pino

| Pino | Função | Vai para |
|------|--------|----------|
| D2 | LED 1 (posição "O"): vermelho | resistor 220 Ω → perna R do LED 1 |
| D3 | LED 1: verde | resistor 220 Ω → perna G do LED 1 |
| D4 | LED 1: azul | resistor 220 Ω → perna B do LED 1 |
| D5 | LED 2 (posição "L"): vermelho | resistor 220 Ω → R do LED 2 |
| D6 | LED 2: verde | resistor 220 Ω → G do LED 2 |
| A0 | LED 2: azul | resistor 220 Ω → B do LED 2 |
| A1 | LED 3 (posição "Á"): vermelho | resistor 220 Ω → R do LED 3 |
| A2 | LED 3: verde | resistor 220 Ω → G do LED 3 |
| A3 | LED 3: azul | resistor 220 Ω → B do LED 3 |
| A4 | Botão "letra certa" (só na aula 04) | botão → GND |
| A5 | Botão "letra errada" (só na aula 04) | botão → GND |
| D7 | SS da leitora 3 | 74HC4050 pino 14 |
| D8 | SS da leitora 2 | 74HC4050 pino 11 |
| D9 | RST (comum às 3 leitoras) | 74HC4050 pino 7 **e** resistor 10 kΩ para 5 V |
| D10 | SS da leitora 1 | 74HC4050 pino 9 |
| D11 | MOSI (SPI) | 74HC4050 pino 5 |
| D12 | MISO (SPI) | pino MISO das 3 leitoras (direto) |
| D13 | SCK (SPI) | 74HC4050 pino 3 |
| 5V | Alimentação | entrada do AMS1117, resistor de pull-up 10 kΩ |
| GND | Terra | GND comum de tudo |

> Os pinos A0–A5 são "analógicos", mas funcionam perfeitamente como pinos
> digitais comuns com `pinMode`/`digitalWrite`.

## 74HC4050: pinagem

```
            ┌───┬─┬───┐
   3,3V  1 ─┤   └─┘   ├─ 16  (não usado)
   Y1    2 ─┤         ├─ 15  Y6  → SDA leitora 3
   A1    3 ─┤         ├─ 14  A6  ← D7
   Y2    4 ─┤         ├─ 13  (não usado)
   A2    5 ─┤         ├─ 12  Y5  → SDA leitora 2
   Y3    6 ─┤         ├─ 11  A5  ← D8
   A3    7 ─┤         ├─ 10  Y4  → SDA leitora 1
   GND   8 ─┤         ├─ 9   A4  ← D10
            └─────────┘
   (o chanfro/bolinha marca o pino 1)
```

| Entrada (do Arduino, 5 V) | Saída (para as leitoras, 3,3 V) | Sinal |
|---------------------------|---------------------------------|-------|
| pino 3 (A1) ← D13 | pino 2 (Y1) → SCK das 3 leitoras | SCK |
| pino 5 (A2) ← D11 | pino 4 (Y2) → MOSI das 3 leitoras | MOSI |
| pino 7 (A3) ← D9  | pino 6 (Y3) → RST das 3 leitoras | RST |
| pino 9 (A4) ← D10 | pino 10 (Y4) → SDA da leitora 1 | SS1 |
| pino 11 (A5) ← D8 | pino 12 (Y5) → SDA da leitora 2 | SS2 |
| pino 14 (A6) ← D7 | pino 15 (Y6) → SDA da leitora 3 | SS3 |

- Pino 1 → 3,3 V; pino 8 → GND.
- Capacitor de 100 nF entre o pino 1 e o pino 8, o mais perto possível do CI.

## Módulo RC522: pinagem (de cada leitora)

| Pino do RC522 | Liga em |
|---------------|---------|
| SDA (é o SS!) | saída do 74HC4050 correspondente (Y4, Y5 ou Y6) |
| SCK | Y1 (pino 2) do 74HC4050 |
| MOSI | Y2 (pino 4) do 74HC4050 |
| MISO | D12 do Arduino (direto) |
| IRQ | **não ligar** |
| GND | GND |
| RST | Y3 (pino 6) do 74HC4050 |
| 3.3V | saída do AMS1117 (**nunca em 5 V!**) |

## LED RGB cátodo comum

```
   R   GND  G   B        A perna mais longa é o GND (cátodo comum).
   │    │   │   │        Ordem mais comum: R, GND, G, B. Confirme
   │    │   │   │        testando (aula 03), pois varia entre fabricantes.
```
