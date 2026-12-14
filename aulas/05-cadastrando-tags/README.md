# Aula 05: Cadastrando as tags

## Objetivos
- Entender que a tag **não guarda a letra**: ela só tem um número (o UID)
- Montar um **dicionário** no código que liga cada UID a uma letra
- Procurar uma tag no dicionário para descobrir qual letra ela representa
- Tratar tags que **não foram cadastradas**

## 1. Quem sabe que a tag é a letra "O"?

Na aula 04 você viu que cada tag tem um **UID**, um número gravado de fábrica,
por exemplo `A3 4F 12 9B`. A tag não sabe nada sobre letras. Quem sabe é o
**programa**, porque ele tem uma tabela assim:

| UID | Letra |
|-----|:-----:|
| `A3 4F 12 9B` | O |
| `5E 01 C7 22` | L |
| `9A 7D 30 E4` | Á |

Essa tabela é o nosso **dicionário**: você procura pela **chave** (o UID) e
encontra o **valor** (a letra). É como a agenda do celular: o número chega,
a agenda mostra o nome.

**Cadastrar** uma tag é acrescentar uma linha nessa tabela.

## 2. O dicionário em C++

```cpp
struct Cadastro {
  const char *uid;
  const char *letra;
};

const Cadastro DICIONARIO[] = {
  {"A3 4F 12 9B", "O"},
  {"5E 01 C7 22", "L"},
  {"9A 7D 30 E4", "Á"},
};
```

- Uma `struct` junta duas informações num pacote só: aqui, um UID e uma letra.
- `DICIONARIO` é uma **lista** (array) desses pacotes.
- O UID fica escrito como **texto**, exatamente como aparece no Monitor Serial.
  Assim dá para copiar e colar, sem converter nada.

## 3. Procurando no dicionário

```cpp
String buscarLetra(const String &uid) {
  for (byte i = 0; i < TAMANHO_DICIONARIO; i++) {
    if (uid == DICIONARIO[i].uid) {
      return DICIONARIO[i].letra;   // achou!
    }
  }
  return "";                        // percorreu tudo e não achou
}
```

O programa olha linha por linha até encontrar o UID. Se chegar ao fim sem
encontrar, a tag **não foi cadastrada** e a função devolve um texto vazio.
Lembre disso no desafio final: **tag desconhecida também é letra errada**.

## 4. Montagem

A mesma da aula 04 (só a leitora 1).

## 5. Código e cadastro

[`05_cadastrar_tags/05_cadastrar_tags.ino`](05_cadastrar_tags/05_cadastrar_tags.ino)

1. Carregue o código e abra o Monitor Serial (115200).
2. Aproxime uma tag. Como ela ainda não está no dicionário, o programa mostra
   uma linha pronta:
   ```
   UID A3 4F 12 9B -> tag NAO cadastrada. Copie a linha abaixo para o DICIONARIO e troque o ?:
     {"A3 4F 12 9B", "?"},
   ```
3. Copie essa linha para dentro do `DICIONARIO` e troque o `?` pela letra.
4. Cole uma etiqueta na tag e escreva a mesma letra nela.
5. Repita para todas as tags: `O`, `L`, `Á` e as distratoras (veja a
   [lista sugerida](../../docs/lista-de-componentes.md#letras-sugeridas-para-cadastrar)).
6. Apague as três linhas de exemplo (`00 00 00 01`...), carregue o código de novo
   e confira: cada tag deve mostrar a sua letra.

> 💾 **Guarde o seu dicionário!** As aulas 06 e 07 usam o mesmo `DICIONARIO`.
> Copie as suas linhas para os sketches dessas aulas.

## 📝 Exercícios
1. Cadastre todas as tags do kit e confira cada uma.
2. Cadastre **duas** tags diferentes como `O`. O programa reconhece as duas? Por quê?
3. O que acontece se você digitar o UID com uma letra minúscula (`a3` no lugar de `A3`)?
   E se trocar a letra `O` pelo número `0` no UID?
4. Mostre no `setup` a lista de todas as letras cadastradas.
5. **Para pensar:** e se uma tag se perder e for trocada por outra? O que precisa mudar?
   Que outra forma existiria de saber a letra de uma tag?

## ✅ Checklist
- [ ] Sei explicar por que a letra fica no programa, e não na tag
- [ ] Sei o que é uma chave e um valor num dicionário
- [ ] Cadastrei e etiquetei todas as tags do kit
- [ ] Guardei o meu `DICIONARIO` para as próximas aulas
