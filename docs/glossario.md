# 📖 Glossário

**Ampère (A) / miliampère (mA):** unidade de corrente elétrica. 1 A = 1000 mA. Um LED usa ~10–20 mA.

**Ânodo / cátodo:** os dois terminais de um LED. A corrente entra pelo ânodo (+) e sai pelo cátodo (−).

**Antena (da leitora):** a trilha em espiral na placa do RC522. Ela cria o campo magnético que alimenta a tag.

**Arduino Uno:** placa com um microcontrolador ATmega328P, que roda o programa que você escreve.

**Barramento:** conjunto de fios compartilhado por vários dispositivos. No SPI, SCK/MOSI/MISO são compartilhados pelas leitoras.

**Bloco (MIFARE):** pedaço de 16 bytes da memória da tag. Gravamos a letra no bloco 4.

**Byte:** 8 bits. Um caractere simples como `O` ocupa 1 byte; `Á` ocupa 2 bytes em UTF-8.

**Cátodo comum:** LED RGB em que os três LEDs internos compartilham o terminal negativo (GND).

**Chave (key) MIFARE:** senha de 6 bytes que protege cada setor da tag. A padrão de fábrica é `FF FF FF FF FF FF`.

**Curto-circuito:** ligação direta entre + e − sem nada limitando a corrente. Esquenta e pode queimar componentes.

**Desacoplamento (capacitor de):** capacitor pequeno perto de um CI que "segura" a tensão estável durante picos de consumo.

**Estado (máquina de estados):** forma de organizar um programa em situações bem definidas (ESPERANDO, CERTA, ERRADA) e regras de transição entre elas.

**GND (terra):** a referência de 0 V do circuito. **Todos os GNDs precisam estar ligados entre si.**

**IDE:** programa onde você escreve e envia o código para o Arduino (Arduino IDE).

**Lei de Ohm:** V = R × I. Relaciona tensão, resistência e corrente.

**MIFARE Classic 1K:** tipo de tag RFID de 13,56 MHz com 1 KB de memória, dividida em 16 setores de 4 blocos.

**MISO / MOSI / SCK / SS:** sinais do SPI. *Master In Slave Out* (dados da leitora para o Arduino), *Master Out Slave In* (dados do Arduino para a leitora), *Serial Clock* (relógio) e *Slave Select* (escolhe com qual leitora falar). No RC522 o pino SS se chama **SDA**.

**Monitor Serial:** janela da IDE onde aparecem as mensagens que o Arduino envia com `Serial.print`.

**Nível lógico:** a tensão que representa 0 (baixo, LOW) e 1 (alto, HIGH). No Uno, HIGH = 5 V; no RC522, HIGH = 3,3 V.

**Ohm (Ω):** unidade de resistência. 1 kΩ = 1000 Ω.

**Protoboard:** placa com furos interligados para montar circuitos sem solda.

**Pull-up:** resistor que mantém um pino em nível alto quando nada está puxando ele para baixo. Evita pino "flutuando".

**PWM:** técnica de ligar e desligar um pino muito rápido para simular tensões intermediárias (brilho de LED). Não é necessária neste projeto, mas aparece nos extras.

**Regulador de tensão:** componente que transforma uma tensão maior (5 V) numa menor e estável (3,3 V).

**RFID:** *Radio Frequency IDentification*: identificação por radiofrequência, sem contato e sem bateria na tag.

**Sketch:** nome que o Arduino dá para um programa (arquivo `.ino`).

**SPI:** protocolo de comunicação serial rápido entre um "mestre" (Arduino) e vários "escravos" (leitoras).

**Tag (PICC):** o cartão/chaveiro/adesivo RFID. Na biblioteca aparece como PICC; a leitora aparece como PCD.

**UID:** número de identificação único gravado de fábrica em cada tag.

**UTF-8:** forma de representar texto em bytes. Letras com acento usam mais de um byte.

**Volt (V):** unidade de tensão ("pressão" elétrica).
