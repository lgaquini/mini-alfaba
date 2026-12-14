# Aula 00: Preparação

## Objetivos
- Entender o que vamos construir e por quê
- Conferir o kit
- Instalar a Arduino IDE com suporte ao ESP32 e testar a placa
- Conhecer as regras básicas de segurança da bancada

## 1. O que é o Mini Alfaba?

O Alfaba usa leitoras RFID para reconhecer letras: cada letra é uma **tag**
(um cartão ou adesivo com um chip e uma antena dentro). Quando você aproxima a tag
de uma leitora, o sistema sabe **qual letra** está **em qual posição** e pode
dizer se a palavra está correta.

O Mini Alfaba é uma versão de bancada com **3 posições**. O objetivo final é
montar a palavra **OLÁ**:

```
   [ leitora 1 ]   [ leitora 2 ]   [ leitora 3 ]
        ⚪              ⚪              ⚪         ← esperando
        O               L               Á
        🟢              🟢              🟢         ← palavra completa!
```

## 2. Confira o kit

Use a [lista de componentes](../../docs/lista-de-componentes.md) como checklist.
Separe os componentes pequenos em potinhos ou num organizador.

Tarefa: **identifique fisicamente** cada item da lista. Se não souber o que é
algum, pesquise ou pergunte. Isso faz parte da aula!

## 3. Instale a Arduino IDE e o suporte ao ESP32

Vamos programar o **ESP32** usando a **Arduino IDE**: a linguagem e as funções
(`digitalWrite`, `delay`, `Serial`...) são as do Arduino; só a placa é outra.

1. Baixe a versão 2.x em <https://www.arduino.cc/en/software>.
2. **Linux:** dê permissão de acesso à porta serial e depois faça logout/login:
   ```bash
   sudo usermod -aG dialout $USER
   ```
3. Na IDE, abra **Arquivo → Preferências** e, em **URLs adicionais do Gerenciador de Placas**, cole:
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
4. **Ferramentas → Placa → Gerenciador de Placas**, procure por `esp32` e instale
   **esp32 by Espressif Systems** (o download é grande, tenha paciência).
5. Conecte o ESP32 pelo USB. O LED vermelho de alimentação da placa acende.
   - Se a porta não aparecer, o cabo pode ser **só de carga**: troque por um cabo de dados.
   - **Windows:** pode ser preciso instalar o driver do chip USB da placa
     (**CP210x** ou **CH340**, está escrito no chip perto do conector USB).
6. Escolha **Ferramentas → Placa → esp32 → ESP32 Dev Module** e, em **Ferramentas → Porta**,
   a porta da placa (`/dev/ttyUSB0` no Linux, `COMx` no Windows).
7. Abra **Arquivo → Exemplos → 01.Basics → Blink**. Antes de carregar, troque as três
   ocorrências de `LED_BUILTIN` por `2` (o LED azul da placa fica no GPIO 2).
8. Clique em **Carregar** (→). O LED azul da placa deve piscar. 🎉

> 💡 Se aparecer `Failed to connect to ESP32` ou `Connecting.....___.....`,
> **segure o botão BOOT** da placa quando aparecer `Connecting...` e solte quando
> a gravação começar.

## 4. Instale a biblioteca das leitoras (vamos usar na aula 04)

**Ferramentas → Gerenciar Bibliotecas**, procure por `MFRC522` e instale a
biblioteca **MFRC522 by GithubCommunity**.

## 5. Segurança na bancada

- ⚡ **Monte e altere circuitos sempre com o USB desconectado.**
- 🔥 Se algo esquentar ou cheirar a queimado: desconecte na hora e chame alguém.
- 🔌 Nunca ligue o pino 3V3 ou o VIN direto no GND (curto-circuito).
- 📡 O ESP32 e as leitoras RFID funcionam com **3,3 V**. O pino **VIN** da placa tem **5 V**:
  nunca ligue ele num GPIO ou nas leitoras.
- 🧹 Mantenha a bancada organizada: fios soltos causam curtos.
- 📓 Anote tudo no caderno de laboratório: o que montou, o que deu certo, o que deu errado.

## ✅ Checklist da aula
- [ ] Kit conferido
- [ ] IDE e suporte ao ESP32 instalados, Blink funcionando
- [ ] Biblioteca MFRC522 instalada
- [ ] Caderno de laboratório iniciado
