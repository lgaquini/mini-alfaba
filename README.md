# Mini Alfaba 🔤📡

Um projeto didático para aprender eletrônica e programação de microcontroladores (ESP32 com a
Arduino IDE) construindo uma versão
reduzida do **Alfaba**: leitoras RFID lado a lado que reconhecem "letras"
(tags RFID) e mostram, por LEDs coloridos, se a palavra está sendo montada corretamente.

**Desafio final:** montar a palavra **OLÁ** com 3 leitoras.

| Cor do LED  | Significado                           |
|-------------|---------------------------------------|
| ⚪ Branco   | Esperando uma letra nesta posição     |
| 🟢 Verde    | Letra certa                           |
| 🔴 Vermelho | Letra errada                          |

---

## Para quem é este material?

Para quem **nunca mexeu com eletrônica**. Cada aula parte do que foi visto
na anterior. Não pule etapas: o circuito final é a soma de todos os
circuitos pequenos que você vai montar ao longo do caminho.

## Roteiro de aulas

| Aula | Tema | Você vai aprender | Tempo sugerido |
|------|------|-------------------|----------------|
| [00](aulas/00-preparacao/) | Preparação | Conferir o kit, instalar a Arduino IDE com suporte ao ESP32, regras de segurança | 1 h |
| [01](aulas/01-esp32-primeiros-passos/) | Primeiros passos com o ESP32 | Estrutura de um programa, `digitalWrite`, Monitor Serial | 2 h |
| [02](aulas/02-led-rgb/) | LED RGB | Como funciona um LED RGB, cálculo de resistor, misturar cores, funções | 2 h |
| [03](aulas/03-logica-e-estados/) | Botões e estados | Entradas digitais, pull-up, `if`, `enum`: simular o jogo sem RFID | 2 h |
| [04](aulas/04-rfid-uma-leitora/) | RFID: uma leitora | Como o RFID funciona, SPI, níveis lógicos (3,3 V), ler o UID de uma tag | 3 h |
| [05](aulas/05-cadastrando-tags/) | Cadastrando as tags | Dicionário UID → letra, procurar numa tabela, tag desconhecida | 2 h |
| [06](aulas/06-tres-leitoras-spi/) | Três leitoras em paralelo | Barramento SPI com vários dispositivos, pino SS, alimentação | 3 h |
| [07](aulas/07-desafio-ola/) | **Desafio final: OLÁ** | Juntar tudo: leitoras + LEDs + lógica do jogo | 3–4 h |
| [08](aulas/08-extras/) | Extras (opcional) | Buzzer, palavras novas, ligação com o Alfaba "de verdade" | livre |

> Os tempos são uma estimativa. Vá no seu ritmo: entender vale mais do que terminar rápido.

## Material de apoio

- 🧰 [Lista de componentes](docs/lista-de-componentes.md): tudo o que vem no kit
- 📌 [Mapa de pinos](docs/pinagem.md): onde cada fio vai no circuito final
- 🛠️ [Solução de problemas](docs/solucao-de-problemas.md): "não funciona, e agora?"
- 📖 [Glossário](docs/glossario.md): os termos novos explicados

## Como usar este repositório

1. Leia o `README.md` da aula antes de montar qualquer coisa.
2. Monte o circuito **com o ESP32 desconectado do USB**.
3. Confira as ligações (de preferência, peça para alguém conferir também).
4. Abra o código da aula (`.ino`) na Arduino IDE, envie para a placa e observe.
5. Faça os **exercícios** do final de cada aula. Eles preparam a próxima.
6. Anote dúvidas e descobertas num caderno de laboratório.

## Estrutura

```
mini-alfaba/
├── README.md                ← você está aqui
├── docs/                    ← material de consulta
├── aulas/
│   ├── 00-preparacao/
│   ├── 01-esp32-primeiros-passos/   (cada aula tem README + código)
│   ├── ...
│   └── 07-desafio-ola/      ← modelo com lacunas (TODO) para você completar
└── solucoes/                ← gabarito do desafio (só abra depois de tentar!)
```
