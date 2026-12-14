# 🛠️ Solução de problemas

Regra de ouro: **desconecte o USB antes de mexer em qualquer fio.**

## ESP32 / IDE

| Sintoma | Causa provável | O que fazer |
|---------|----------------|-------------|
| A porta não aparece na IDE | Cabo USB só de carga; falta o driver CP210x ou CH340 (Windows) | Troque o cabo; instale o driver; no Linux, adicione seu usuário ao grupo `dialout` e faça logout/login |
| `Failed to connect to ESP32` / fica em `Connecting.....___` | A placa não entrou no modo de gravação | Segure o botão **BOOT** quando aparecer `Connecting...` e solte quando a gravação começar |
| A placa não liga ou não grava depois de montar o circuito | Algo forçando um pino de boot (GPIO 0, 2, 12, 15) | Desconecte os fios desses pinos e tente de novo; **nunca** ligue um pull-up externo no GPIO 12 |
| `Brownout detector was triggered` e a placa reinicia | Alimentação fraca (cabo ruim, porta USB fraca, hub) | Troque o cabo ou a porta USB; ligue direto no computador |
| `ESP32 Dev Module` não aparece na lista de placas | Suporte ao ESP32 não instalado | Veja a aula 00: URL nas Preferências + Gerenciador de Placas |
| `Permission denied: '/dev/ttyUSB0'` ou porta ocupada | Sem permissão na porta (Linux) ou porta em uso | `sudo usermod -aG dialout $USER`; feche outros Monitores Seriais |
| Monitor Serial mostra símbolos estranhos | Velocidade diferente da do código | Ajuste para **115200** baud no canto da janela |
| `MFRC522.h: No such file or directory` | Biblioteca não instalada | Gerenciador de Bibliotecas → instale **MFRC522** (GithubCommunity) |

## LEDs

| Sintoma | Causa provável | O que fazer |
|---------|----------------|-------------|
| LED não acende | Invertido; resistor na fileira errada da protoboard | Confira a perna longa; confira se o resistor "atravessa" a divisória certa |
| Cores trocadas (pedi verde, saiu azul) | Ordem das pernas diferente no seu LED | Rode o teste da aula 02 e corrija os números dos pinos no código |
| LED acende ao contrário (HIGH apaga) | LED é **ânodo comum** | Veja a observação na aula 02 |
| "Branco" puxado para azul/rosa | Cada cor tem brilho diferente | Normal! Para equilibrar, aumente o resistor da cor mais forte (ex.: 220 Ω no vermelho) |
| Verde e azul bem fracos | Com 3,3 V sobra pouca tensão para eles (veja a aula 02) | Normal até certo ponto; se precisar, use 47–68 Ω só no verde e no azul |

## Leitoras RFID

| Sintoma | Causa provável | O que fazer |
|---------|----------------|-------------|
| `Versão do firmware: 0x00` ou `0xFF` | A leitora não está respondendo: fio solto ou trocado, sem 3,3 V, solda ruim | Meça 3,3 V entre 3.3V e GND do módulo; confira SDA/SCK/MOSI/MISO; refaça soldas |
| Versão OK (`0x91` ou `0x92`), mas não lê tags | Tag incompatível (125 kHz) ou longe demais | Use MIFARE 13,56 MHz; encoste a tag na antena (alcance ~2–4 cm) |
| Uma leitora funciona sozinha, mas não com as outras | Dois SS no mesmo pino; MISO mal ligado | Cada leitora precisa do **seu** pino SS; rode o sketch da aula 06 |
| Leituras falham às vezes | Leitoras perto demais (antenas interferem) | Afaste as leitoras ~10 cm umas das outras |
| Tudo funciona no começo e depois trava | Mau contato na alimentação 3,3 V; cabo USB ruim | Meça 3,3 V em cada leitora; troque o cabo USB |
| Aparece "tag não cadastrada" | O UID dessa tag não está no `DICIONARIO` | Cadastre com o sketch da aula 05 |
| Cadastrei, mas continua "não cadastrada" | UID digitado errado (minúscula, `O` no lugar de `0`, espaço a mais) ou dicionário colado só num sketch | Copie a linha direto do Monitor Serial; confira se o sketch que está rodando tem o seu dicionário |

## Como usar o multímetro para achar o defeito

1. Escala de **tensão contínua (V⎓, 20 V)**, ponta preta no GND.
2. Meça o pino 3V3 do ESP32: deve dar **~3,3 V**.
3. Meça os pinos 3.3V de cada leitora: **~3,3 V**.
4. Com o USB desconectado, use a escala de **continuidade** (bip) para
   verificar se um fio realmente liga um ponto ao outro.
