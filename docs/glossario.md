# 📖 Glossário

**Ampère (A) / miliampère (mA):** unidade de corrente elétrica. 1 A = 1000 mA. Um LED usa ~10–20 mA.

**Ânodo / cátodo:** os dois terminais de um LED. A corrente entra pelo ânodo (+) e sai pelo cátodo (−).

**Antena (da leitora):** a trilha em espiral na placa do RC522. Ela cria o campo magnético que alimenta a tag.

**Arduino:** plataforma (IDE + linguagem + bibliotecas) que usamos para programar o ESP32. Também é o nome de uma família de placas, como o Arduino Uno.

**Barramento:** conjunto de fios compartilhado por vários dispositivos. No SPI, SCK/MOSI/MISO são compartilhados pelas leitoras.

**Byte:** 8 bits. O UID de uma tag MIFARE Classic tem 4 bytes, mostrados em hexadecimal (ex.: `A3 4F 12 9B`).

**Cátodo comum:** LED RGB em que os três LEDs internos compartilham o terminal negativo (GND).

**Curto-circuito:** ligação direta entre + e − sem nada limitando a corrente. Esquenta e pode queimar componentes.

**Dicionário:** tabela de consulta em que cada **chave** leva a um **valor**. No projeto, a chave é o UID da tag e o valor é a letra que ela representa.

**Desacoplamento (capacitor de):** capacitor pequeno perto de um CI que "segura" a tensão estável durante picos de consumo.

**Estado (máquina de estados):** forma de organizar um programa em situações bem definidas (ESPERANDO, CERTA, ERRADA) e regras de transição entre elas.

**GND (terra):** a referência de 0 V do circuito. **Todos os GNDs precisam estar ligados entre si.**

**ESP32:** microcontrolador de 3,3 V com Wi-Fi e Bluetooth. Usamos a placa **ESP32 DevKit V1**, que roda o programa que você escreve.

**GPIO:** *General Purpose Input/Output*: pino de uso geral, que pode ser entrada ou saída. No código, o pino é chamado pelo número do GPIO (ex.: GPIO 32 → `32`).

**IDE:** programa onde você escreve e envia o código para a placa (Arduino IDE).

**Lei de Ohm:** V = R × I. Relaciona tensão, resistência e corrente.

**MIFARE Classic 1K:** tipo de tag RFID de 13,56 MHz com um UID de 4 bytes. É a tag que vem com o RC522.

**MISO / MOSI / SCK / SS:** sinais do SPI. *Master In Slave Out* (dados da leitora para o ESP32), *Master Out Slave In* (dados do ESP32 para a leitora), *Serial Clock* (relógio) e *Slave Select* (escolhe com qual leitora falar). No RC522 o pino SS se chama **SDA**.

**Monitor Serial:** janela da IDE onde aparecem as mensagens que o ESP32 envia com `Serial.print`. Neste curso, sempre em **115200 baud**.

**Nível lógico:** a tensão que representa 0 (baixo, LOW) e 1 (alto, HIGH). No ESP32 e no RC522, HIGH = 3,3 V; num Arduino Uno, HIGH = 5 V.

**Ohm (Ω):** unidade de resistência. 1 kΩ = 1000 Ω.

**Pino de boot (strapping):** pino que o ESP32 lê no instante em que liga para decidir como iniciar (GPIO 0, 2, 5, 12, 15). Evite ligar neles coisas que forcem um nível fixo.

**Protoboard:** placa com furos interligados para montar circuitos sem solda.

**Pull-up:** resistor que mantém um pino em nível alto quando nada está puxando ele para baixo. Evita pino "flutuando".

**PWM:** técnica de ligar e desligar um pino muito rápido para simular tensões intermediárias (brilho de LED). No ESP32 funciona em qualquer pino de saída. Não é necessária neste projeto, mas aparece nos extras.

**Regulador de tensão:** componente que transforma uma tensão maior (5 V) numa menor e estável (3,3 V). A DevKit tem um embutido: é ele que alimenta o pino 3V3.

**RFID:** *Radio Frequency IDentification*: identificação por radiofrequência, sem contato e sem bateria na tag.

**Sketch:** nome que a Arduino IDE dá para um programa (arquivo `.ino`).

**SPI:** protocolo de comunicação serial rápido entre um "mestre" (ESP32) e vários "escravos" (leitoras).

**Struct:** forma de juntar várias informações num pacote só. No dicionário, cada `Cadastro` junta um UID e uma letra.

**Tag (PICC):** o cartão/chaveiro/adesivo RFID. Na biblioteca aparece como PICC; a leitora aparece como PCD.

**UID:** número de identificação único gravado de fábrica em cada tag. O programa usa o UID para procurar a letra no dicionário.

**Volt (V):** unidade de tensão ("pressão" elétrica).
