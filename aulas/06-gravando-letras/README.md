# Aula 06: Gravando letras nas tags

## Objetivos
- Entender como é organizada a memória de uma tag MIFARE Classic 1K
- Gravar uma letra na tag
- Ler a letra de volta
- Entender por que `Á` ocupa mais espaço que `A`

## 1. Duas formas de transformar uma tag em letra

| Abordagem | Como funciona | Vantagem | Desvantagem |
|-----------|---------------|----------|-------------|
| **Tabela de UIDs** | O código tem uma lista: "UID `A3 4F 12 9B` = O" | Não precisa gravar nada | Cada tag nova exige mudar o código |
| **Letra gravada na tag** | A letra fica escrita na memória da própria tag | Qualquer leitora/programa entende qualquer tag; trocar tags não exige mudar o código | Precisa gravar cada tag uma vez |

Vamos usar a **letra gravada na tag**: a "letra" passa a ser um dado da tag,
e não do programa.

## 2. A memória da MIFARE Classic 1K

```
 1 KB = 16 setores × 4 blocos × 16 bytes

 Setor 0:  bloco 0 (UID e dados do fabricante, só leitura)  | blocos 1, 2 | bloco 3 (chaves)
 Setor 1:  bloco 4 ← AQUI GRAVAMOS A LETRA                  | blocos 5, 6 | bloco 7 (chaves)
 ...
```

- O **último bloco de cada setor** guarda as chaves de acesso: **nunca grave nele**, ou a tag pode ficar inutilizada.
- Para ler ou gravar um bloco, a leitora precisa **se autenticar** com a chave do setor.
  Em tags novas a chave é `FF FF FF FF FF FF`.

## 3. Texto, bytes e acentos

O computador guarda texto como números (bytes). Na codificação **UTF-8**:

| Caractere | Bytes | Quantos bytes |
|-----------|-------|:-------------:|
| `O` | `4F` | 1 |
| `L` | `4C` | 1 |
| `A` | `41` | 1 |
| `Á` | `C3 81` | **2** |

O bloco tem 16 bytes: gravamos a letra no começo e completamos com zeros.
Para o programa, `A` e `Á` são **coisas diferentes**: ótimo para testar letras erradas!

## 4. Montagem

A mesma da aula 05 (só a leitora 1).

## 5. Código

[`06_gravar_letra/06_gravar_letra.ino`](06_gravar_letra/06_gravar_letra.ino)

1. Carregue o código e abra o Monitor Serial.
2. No canto inferior da janela, selecione **"Nova linha"** (*New Line*) e **9600 baud**.
3. Digite a letra (ex.: `O`) e tecle Enter.
4. Aproxime a tag e **segure até aparecer a confirmação**.
5. Cole uma etiqueta na tag e escreva a letra nela.
6. Repita para todas as tags: `O`, `L`, `Á` e as distratoras (veja a
   [lista sugerida](../../docs/lista-de-componentes.md#letras-sugeridas-para-gravar)).

O programa sempre lê de volta o que gravou e mostra o resultado: assim você
tem certeza de que a gravação deu certo.

## 📝 Exercícios
1. Grave a palavra `ALFABA` inteira numa só tag (cabe em 16 bytes?). Leia de volta.
2. O que acontece se você afastar a tag no meio da gravação? Veja a mensagem de erro.
3. Modifique o programa da aula 05 para mostrar a **letra** em vez do UID.
   (Dica: copie a função `lerLetra` deste sketch.)
4. Por que é importante ler de volta depois de gravar?

## ✅ Checklist
- [ ] Sei o que são setores, blocos e chaves
- [ ] Gravei e etiquetei todas as tags do kit
- [ ] Entendi por que `Á` usa 2 bytes
