# Aula 07: 🏆 Desafio final: OLÁ

Hora de juntar tudo: as **3 leitoras** (aula 06), os **3 LEDs RGB** (aula 02),
o **dicionário de tags** (aula 05) e a **lógica de estados** (aula 03).

## O comportamento esperado

| Situação | LED da posição |
|----------|----------------|
| Nenhuma tag sobre a leitora | ⚪ Branco |
| Tag com a letra certa para aquela posição | 🟢 Verde |
| Tag com qualquer outra letra, ou não cadastrada | 🔴 Vermelho |
| Tag retirada | volta para ⚪ Branco |
| As 3 posições certas: **O L Á** | 🟢🟢🟢 piscam comemorando! |

Exemplos:

```
  O   L   A     →   🟢 🟢 🔴     ("A" sem acento não é "Á"!)
  O   L   Á     →   🟢 🟢 🟢  🎉
  L   O   Á     →   🔴 🔴 🟢     (letras certas, posições erradas)
  0   L   Á     →   🔴 🟢 🟢     (zero não é a letra O)
```

## 1. Montagem

Se você seguiu as aulas, **o circuito já está pronto**: os LEDs da aula 02
continuam nos GPIO 32, 33, 25, 26, 27, 14, 13, 4 e 21, e as leitoras da aula 06 estão ligadas.
Os botões da aula 03 podem ser retirados.

Antes de carregar o código, **cole o seu `DICIONARIO` da aula 05** no lugar dos exemplos.

Confira tudo com o [mapa de pinos](../../docs/pinagem.md) e prenda as leitoras
numa base, espaçadas ~10 cm, com o LED de cada posição logo acima da sua leitora.

## 2. Planeje antes de programar

Antes de abrir o código, responda no caderno:

1. Quais informações o programa precisa **guardar** para cada posição?
2. O que muda o estado de **ESPERANDO** para **CERTA** ou **ERRADA**?
3. O que faz o estado **voltar** para ESPERANDO?
4. Desenhe o diagrama de estados (círculos = estados, setas = o que provoca a mudança).

## 3. O código-modelo

Abra [`07_desafio_ola.ino`](07_desafio_ola.ino).
A comunicação com as leitoras está pronta. Você vai completar os **TODOs**, nesta ordem:

| TODO | O que fazer | Como testar |
|------|-------------|-------------|
| 1 | `mostrarEstado`: cor de acordo com o estado | Mude o estado inicial no `setup` para CERTA/ERRADA e veja a cor |
| 2 | Detectar a tag, buscar a letra no dicionário e decidir CERTA/ERRADA | Coloque tags: o LED deve mudar (mas ainda não volta ao branco) |
| 3 | Detectar a **retirada** da tag | Tire a tag: o LED volta ao branco |
| 4 | `todasCertas` | Monte OLÁ: deve aparecer "PARABENS" no Monitor Serial |
| 5 | `comemorar` | Monte OLÁ: os LEDs piscam |

> **Teste depois de cada TODO.** Se escrever tudo de uma vez e não funcionar,
> fica muito mais difícil descobrir onde está o erro.

## 4. Como o programa sabe que a tag foi retirada?

Depois de lida, a tag é colocada em **HALT** ("dormindo"), para não ser lida
repetidamente. A função `tagPresente` manda um comando de **WAKEUP** ("acorde!"):
se alguma tag responder, ela ainda está lá.

Às vezes uma resposta se perde mesmo com a tag parada. Por isso só
consideramos a tag retirada depois de **3 falhas seguidas** (`FALHAS_PARA_REMOCAO`).
Isso é uma forma de **filtragem**, muito comum em sistemas com sensores.

## 5. Quando terminar

Compare sua solução com o [gabarito](../../solucoes/07_ola_completo.ino).
Não precisa ser igual: se funciona e você sabe explicar, está certo!

## 📝 Desafios extras
1. Troque a palavra para `SOL` ou `MAR` (você vai precisar cadastrar novas tags).
   Quantas linhas do código precisaram mudar?
2. Mostre no Monitor Serial a palavra que está sendo formada, ex.: `O _ A`.
3. Se a mesma tag for colocada numa leitora e retirada várias vezes, conte as tentativas e mostre ao completar a palavra.
4. **Pergunta para a próxima reunião do lab:** o que precisaria mudar para ter
   10 posições? E o que limita esse número no ESP32 (pinos? memória? tempo de leitura?)

## ✅ Checklist final
- [ ] Branco/verde/vermelho funcionam nas 3 posições
- [ ] Retirar a tag volta ao branco
- [ ] OLÁ completo dispara a comemoração
- [ ] Sei explicar cada parte do circuito e do código
- [ ] Fotos e vídeo do protótipo funcionando salvos (para o relatório!)
