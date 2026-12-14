# Aula 04: RFID com uma leitora

## Objetivos
- Entender como o RFID funciona
- Entender o que é **SPI** e **nível lógico**
- Montar a alimentação de 3,3 V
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

## 2. Como o ESP32 conversa com a leitora: SPI

O RC522 usa o protocolo **SPI**, com 4 fios de sinal:

| Sinal | Nome no RC522 | Direção | Função |
|-------|---------------|---------|--------|
| SCK | SCK | ESP32 → leitora | Relógio: marca o ritmo dos bits |
| MOSI | MOSI | ESP32 → leitora | Dados que o ESP32 envia |
| MISO | MISO | leitora → ESP32 | Dados que a leitora responde |
| SS | **SDA** | ESP32 → leitora | "Estou falando com você" (ativo em LOW) |

No ESP32, o barramento SPI padrão (chamado **VSPI**) usa os pinos **GPIO 18 (SCK),
23 (MOSI) e 19 (MISO)**. O SS pode ser qualquer pino de saída: usaremos o **GPIO 5**
para a leitora 1. Há também o **RST** (reset), no **GPIO 22**.

## 3. Níveis lógicos: por que ligamos direto?

O **nível lógico** é a tensão que representa o "1" (HIGH). No ESP32, HIGH = **3,3 V**,
e o RC522 também trabalha com **3,3 V**: os dois "falam a mesma língua", então
os fios vão **direto** de um para o outro.

Nem sempre é assim. Um Arduino Uno, por exemplo, trabalha com **5 V**: ligado
direto, ele mandaria 5 V para as entradas do RC522, acima do que o chip aceita.
Nesse caso seria preciso um **conversor de nível** no meio do caminho.
Foi um dos motivos para usarmos o ESP32 neste projeto.

A **alimentação** das leitoras vem do pino **3V3** da placa. Ele é a saída de um
regulador que fica na própria DevKit e fornece corrente de sobra para as 3 leitoras.

> ⚠️ O pino **VIN** (às vezes escrito **5V**) tem 5 V vindos do USB.
> **Nunca** ligue as leitoras nele, nem ligue ele em qualquer GPIO.

## 4. Montagem (desconectado do USB!)

Use a segunda protoboard para a parte de RFID. Monte **em etapas e teste cada uma**.

### Etapa A: alimentação 3,3 V
```
 ESP32 3V3 ──► trilha + da protoboard  (esta trilha é 3,3 V!)
 ESP32 GND ──► trilha − da protoboard
```
🔍 **Teste:** ligue o USB e meça a trilha com o multímetro (escala V⎓ 20 V):
tem que dar **~3,3 V**. Marque a trilha com fita: "3,3 V".

### Etapa B: pull-up do RST

Coloque um **resistor de 10 kΩ entre o GPIO 22 e a trilha de 3,3 V**.
Motivo: ao iniciar, a biblioteca transforma o GPIO 22 em **entrada** por um instante.
Sem o resistor, o fio do RST ficaria flutuando (lembra da aula 03?) e as leitoras
poderiam desligar sozinhas. Com ele, o RST fica sempre em nível alto (leitora ligada).

### Etapa C: leitora 1
| RC522 | Liga em |
|-------|---------|
| 3.3V | trilha 3,3 V |
| GND | trilha GND |
| SDA | GPIO 5 |
| SCK | GPIO 18 |
| MOSI | GPIO 23 |
| MISO | GPIO 19 |
| RST | GPIO 22 |
| IRQ | não ligar |

## 5. Código

[`04_ler_uid/04_ler_uid.ino`](04_ler_uid/04_ler_uid.ino)

1. Carregue o código e abra o Monitor Serial (115200).
2. A primeira linha mostra a **versão do firmware** da leitora:
   - `0x91` ou `0x92` → a leitora está conversando com o ESP32 ✅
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
- [ ] Sei explicar por que o ESP32 e o RC522 podem ser ligados direto
- [ ] A leitora mostra a versão do firmware e lê UIDs
