# Aula 04: RFID com uma leitora

## Objetivos
- Entender como o RFID funciona
- Entender o que é **SPI** e **nível lógico**
- Montar a alimentação de 3,3 V e o conversor de nível
- Ligar uma leitora RC522 e ler o **UID** de uma tag

## 1. Como o RFID funciona

```
   LEITORA (RC522)                         TAG (cartão/adesivo)
  ┌─────────────────┐   campo magnético   ┌──────────────┐
  │  antena  ))))   │ ─────────────────►  │ ((( antena   │
  │                 │      13,56 MHz      │    + chip    │
  │                 │ ◄─────────────────  │  (sem bateria│
  └─────────────────┘     resposta        └──────────────┘
```

1. A antena da leitora cria um **campo magnético** que oscila 13,56 milhões de vezes por segundo.
2. A antena da tag (uma bobina) capta esse campo e gera energia por **indução**: é isso
   que alimenta o chip. A tag **não tem bateria**.
3. O chip responde "modulando" o campo, e a leitora decodifica a resposta.
4. Alcance: poucos centímetros (2 a 4 cm com o RC522).

Toda tag tem um **UID** (identificador único) gravado de fábrica. É com ele que
o programa vai descobrir qual letra cada tag representa (aula 05).

## 2. Como o Arduino conversa com a leitora: SPI

O RC522 usa o protocolo **SPI**, com 4 fios de sinal:

| Sinal | Nome no RC522 | Direção | Função |
|-------|---------------|---------|--------|
| SCK | SCK | Arduino → leitora | Relógio: marca o ritmo dos bits |
| MOSI | MOSI | Arduino → leitora | Dados que o Arduino envia |
| MISO | MISO | leitora → Arduino | Dados que a leitora responde |
| SS | **SDA** | Arduino → leitora | "Estou falando com você" (ativo em LOW) |

No Uno, SCK, MOSI e MISO têm pinos fixos (**D13, D11, D12**). O SS pode ser qualquer pino.
Usaremos **D10** para a leitora 1. Há também o **RST** (reset), no **D9**.

## 3. ⚠️ Níveis lógicos: 5 V × 3,3 V

O Arduino Uno trabalha com **5 V**; o RC522, com **3,3 V**. Duas consequências:

1. **Alimentação:** a leitora é alimentada com 3,3 V. O pino 3,3 V do Uno fornece pouca
   corrente (no máximo ~150 mA) e, com 3 leitoras, ficaríamos perto do limite. Por isso
   usamos o **regulador AMS1117**, que fornece bem mais.
2. **Sinais:** quando o Arduino coloca HIGH (5 V) num fio, isso passa do limite do RC522.
   O **74HC4050**, alimentado em 3,3 V, recebe 5 V na entrada e entrega 3,3 V na saída.
   No sentido contrário (MISO), 3,3 V já é entendido como HIGH pelo Arduino, então o
   fio vai direto.

## 4. Montagem (desconectado do USB!)

Use a segunda protoboard para a parte de RFID. Monte **em etapas e teste cada uma**.

### Etapa A: alimentação 3,3 V
```
 Arduino 5V  ──► VIN  (ou IN) do AMS1117
 Arduino GND ──► GND do AMS1117 ──► trilha − da protoboard
 VOUT (ou OUT) do AMS1117 ──► trilha + da protoboard  (esta trilha agora é 3,3 V!)
```
🔍 **Teste:** ligue o USB e meça a trilha: tem que dar **~3,3 V**. Marque a trilha com fita: "3,3 V".

### Etapa B: 74HC4050
Coloque o CI atravessando a divisória central (chanfro para a esquerda).
Veja a pinagem completa em [docs/pinagem.md](../../docs/pinagem.md#74hc4050-pinagem).

```
 pino 1 → 3,3 V      pino 8 → GND      capacitor 100 nF entre pino 1 e pino 8
 D13 → pino 3   |  pino 2  → SCK  da leitora
 D11 → pino 5   |  pino 4  → MOSI da leitora
 D9  → pino 7   |  pino 6  → RST  da leitora
 D10 → pino 9   |  pino 10 → SDA  da leitora 1
```
Os pinos 11 e 14 (entradas das leitoras 2 e 3) serão usados na aula 06. Até lá,
**ligue-os ao GND**: entradas CMOS soltas ficam flutuando (lembra da aula 03?).

Coloque também um **resistor de 10 kΩ entre D9 e o 5 V** do Arduino (pull-up do RST).
Motivo: ao iniciar, a biblioteca transforma o D9 em **entrada** por um instante. Sem o
resistor, a entrada do 74HC4050 ficaria flutuando e as leitoras poderiam desligar
sozinhas. Com ele, o RST fica sempre em nível alto (leitora ligada).

### Etapa C: leitora 1
| RC522 | Liga em |
|-------|---------|
| 3.3V | trilha 3,3 V |
| GND | trilha GND |
| SDA | pino 10 do 74HC4050 |
| SCK | pino 2 do 74HC4050 |
| MOSI | pino 4 do 74HC4050 |
| MISO | **D12** do Arduino (direto) |
| RST | pino 6 do 74HC4050 |
| IRQ | não ligar |

## 5. Código

[`04_ler_uid/04_ler_uid.ino`](04_ler_uid/04_ler_uid.ino)

1. Carregue o código e abra o Monitor Serial (9600).
2. A primeira linha mostra a **versão do firmware** da leitora:
   - `0x91` ou `0x92` → a leitora está conversando com o Arduino ✅
   - `0x00` ou `0xFF` → problema de ligação ❌ (veja [solução de problemas](../../docs/solucao-de-problemas.md))
3. Aproxime uma tag: o UID aparece em hexadecimal.

## 📝 Exercícios
1. Leia o UID de todas as tags do kit e anote numa tabela no caderno.
2. Qual a distância máxima de leitura? Ela muda se houver algo entre a tag e a leitora (papel, mão, celular, metal)?
3. Faça o LED RGB 1 piscar verde quando uma tag for lida.
4. **Pensando no projeto:** dá para usar o UID para saber qual letra é a tag?
   Como o programa faria isso? (É o que vamos fazer na aula 05.)

## ✅ Checklist
- [ ] Sei explicar como a tag recebe energia sem bateria
- [ ] Sei para que serve cada fio do SPI
- [ ] Entendi por que precisamos do AMS1117 e do 74HC4050
- [ ] A leitora mostra a versão do firmware e lê UIDs
