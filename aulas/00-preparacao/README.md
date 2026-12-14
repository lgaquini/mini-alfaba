# Aula 00: Preparação

## Objetivos
- Entender o que vamos construir e por quê
- Conferir o kit
- Instalar e testar a Arduino IDE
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

## 3. Instale a Arduino IDE

1. Baixe a versão 2.x em <https://www.arduino.cc/en/software>.
2. **Linux:** dê permissão de acesso à porta serial e depois faça logout/login:
   ```bash
   sudo usermod -aG dialout $USER
   ```
3. Conecte o Arduino pelo USB. O LED **ON** da placa acende.
4. Na IDE: **Ferramentas → Placa → Arduino Uno** e **Ferramentas → Porta** → escolha a porta
   (`/dev/ttyACM0` ou `/dev/ttyUSB0` no Linux, `COMx` no Windows).
5. Abra **Arquivo → Exemplos → 01.Basics → Blink** e clique em **Carregar** (→).
6. O LED marcado com **L** na placa deve piscar. 🎉

## 4. Instale a biblioteca das leitoras (vamos usar na aula 05)

**Ferramentas → Gerenciar Bibliotecas**, procure por `MFRC522` e instale a
biblioteca **MFRC522 by GithubCommunity**.

## 5. Segurança na bancada

- ⚡ **Monte e altere circuitos sempre com o USB desconectado.**
- 🔥 Se algo esquentar ou cheirar a queimado: desconecte na hora e chame alguém.
- 🔌 Nunca ligue o pino 5V direto no GND (curto-circuito).
- 📡 As leitoras RFID funcionam com **3,3 V**. Ligar em 5 V pode danificá-las.
- 🧹 Mantenha a bancada organizada: fios soltos causam curtos.
- 📓 Anote tudo no caderno de laboratório: o que montou, o que deu certo, o que deu errado.

## ✅ Checklist da aula
- [ ] Kit conferido
- [ ] IDE instalada e Blink funcionando
- [ ] Biblioteca MFRC522 instalada
- [ ] Caderno de laboratório iniciado
