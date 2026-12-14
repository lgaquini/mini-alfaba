# Aula 03: Botões, decisões e estados

Antes de entrar no RFID (que é a parte mais complexa), vamos **simular** o
comportamento de uma posição do Mini Alfaba usando dois botões. Assim você
aprende a lógica do jogo separada da comunicação com as leitoras.

## Objetivos
- Ler entradas digitais (`digitalRead`)
- Entender por que um pino "flutuando" é um problema, e o que é **pull-up**
- Tomar decisões com `if`/`else`
- Organizar o programa em **estados** com `enum` e `switch`

## 1. A ideia da simulação

| Situação real | Simulação |
|---------------|-----------|
| Nenhuma tag sobre a leitora | Nenhum botão pressionado → ⚪ branco |
| Tag com a letra **certa** sobre a leitora | Segurando o botão **CERTA** → 🟢 verde |
| Tag com a letra **errada** sobre a leitora | Segurando o botão **ERRADA** → 🔴 vermelho |
| Tirar a tag | Soltar o botão → volta ao ⚪ branco |

## 2. Entradas e pull-up

Um pino de entrada **desconectado** fica "flutuando": lê HIGH ou LOW
aleatoriamente (tente encostar o dedo!). Para resolver, usamos um resistor
de **pull-up**, que mantém o pino em HIGH até o botão ligá-lo ao GND.

O ESP32 já tem esse resistor **dentro do chip**. Basta usar:

```cpp
pinMode(PINO_BOTAO, INPUT_PULLUP);
```

Atenção à lógica **invertida**: botão solto = `HIGH`, botão apertado = `LOW`.

## 3. Montagem

Mantenha o LED RGB 1 da aula 02 e acrescente:

```
 GPIO 15 ──── botão "CERTA"  ──── GND
 GPIO 12 ──── botão "ERRADA" ──── GND
```

> O botão táctil tem 4 pernas, ligadas duas a duas. Coloque-o **atravessando
> a divisória central** da protoboard e use pernas em diagonal se estiver em dúvida.

## 4. Estados

Um programa organizado em **estados** responde à pergunta "em que situação
estou agora?". Para cada posição do Mini Alfaba há três estados:

```
                      ┌───────────────┐
        colocou tag   │   ESPERANDO   │   colocou tag
        CERTA ┌───────│      ⚪       │───────┐ ERRADA
              ▼       └───────────────┘       ▼
       ┌────────────┐     ▲         ▲     ┌────────────┐
       │   CERTA 🟢 │─────┘         └─────│  ERRADA 🔴 │
       └────────────┘  tirou a tag         └────────────┘
                                   tirou a tag
```

Em C++, usamos um `enum` para dar nomes aos estados:

```cpp
enum Estado { ESPERANDO, CERTA, ERRADA };
Estado estadoAtual = ESPERANDO;
```

## 5. Código

[`03_simulador_botoes/03_simulador_botoes.ino`](03_simulador_botoes/03_simulador_botoes.ino)

Repare que o programa **só imprime no Monitor Serial quando o estado muda**.
Essa é uma técnica muito útil: compare o estado novo com o anterior.

## 📝 Exercícios
1. O que acontece se você apertar os dois botões ao mesmo tempo? Por quê? Qual seria um comportamento melhor?
2. Faça o LED **piscar** em vermelho (em vez de ficar fixo) quando a letra estiver errada.
3. Conte quantas vezes a letra certa foi colocada e mostre no Monitor Serial.
4. **Pensando no projeto:** com 3 posições, como você guardaria o estado de cada uma?
   (Dica: `Estado estados[3];`.) Como saberia que a palavra inteira está certa?

## ✅ Checklist
- [ ] Entendi o que é pull-up e por que a lógica do botão é invertida
- [ ] Sei usar `if`, `enum` e `switch`
- [ ] O simulador funciona: branco / verde / vermelho
