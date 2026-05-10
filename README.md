# Trabalho 1 — Escalonador FCFS (SO)

Código pronto na pasta `Arquivo Comprimido/`. O que a prof pediu era completar o `scheduler.cpp`: ler o `.txt`, rodar **FCFS** (First Come, First Served — “quem chega primeiro, usa a CPU primeiro”), montar o **diagrama de Gantt** e calcular **retorno**, **espera**, **resposta** e as **médias**.

## O que é FCFS aqui

- Os processos entram numa fila pela **ordem de chegada** (`chegada` no arquivo).
- Se dois têm o mesmo instante de chegada, mantém a ordem em que apareceram no arquivo (isso é o `stable_sort` no código).
- A CPU executa **um de cada vez**, até o fim do burst (`cpu`), sem preemptar (ninguém “tira” o processo do meio).
- Se o relógio já passou da chegada do próximo, ele começa na hora. Se o relógio ainda está **antes** da chegada do próximo, o sistema fica **ocioso**: no Gantt aparece um bloco `inicio-fim IDLE`.

## Formato do arquivo de entrada

Exemplo (`caso_1.txt`):

- Linha `n=4` — quantidade de processos (tem que bater com as linhas de processo).
- Linhas começando com `#` são comentário e são ignoradas.
- Cada processo: `id chegada cpu` (ex.: `P1 0 8`).

## Como compilar e rodar

Na pasta do `.cpp`:

```bash
g++ scheduler.cpp -o scheduler
./scheduler caso_1.txt saida.txt
```

Troca `caso_1.txt` por `caso_2.txt` ou `caso_3.txt` para testar os outros. O segundo argumento é só o nome do arquivo de saída (pode ser `saida.txt` sempre).

## Formato do arquivo de saída

1. **GANTT:** uma linha por intervalo, no formato `inicio-fim ID` ou `inicio-fim IDLE`.
2. **RESULTADOS:** para cada processo (já na ordem de escalonamento = ordenado por chegada):
   - `TERMINO` — instante em que o processo termina o burst de CPU.
   - `RETORNO` — quanto tempo ele ficou no sistema desde a chegada até terminar: `termino - chegada`.
   - `ESPERA` — tempo parado na fila (não usando CPU): `retorno - cpu`.
   - `RESPOSTA` — quanto tempo esperou até a **primeira** vez que pegou CPU: `primeira_execucao - chegada`.

3. **MEDIAS:** média aritmética das três métricas em cima de todos os processos (2 casas decimais).

## O que o código faz (por partes)

- `lerArquivoEntrada` — abre o `.txt`, ignora comentário, lê `n` e valida se o número de processos fecha.
- Depois do `stable_sort` por `chegada`, o laço principal:
  - Se `tempoAtual < chegada`, empurra `tempoAtual-chegada IDLE` no vetor `gantt` e avança o relógio.
  - Define `primeira_execucao`, calcula `termino = tempoAtual + cpu`, empurra `inicio-fim id` no Gantt, atualiza `tempoAtual`.
- Em seguida calcula retorno/espera/resposta e as médias.
- `escreverSaida` — grava tudo no arquivo que você passou na linha de comando.

## Conferência rápida com os casos de exemplo

Valores que o programa gera (útil pra bater com o gabarito `Saidas_esperadas.docx` da prof):

**caso_1:** Gantt `0-8 P1`, `8-12 P2`, `12-21 P3`, `21-26 P4`. Médias: retorno 15,25 / espera 8,75 / resposta 8,75.

**caso_2:** Tem intervalo ocioso entre P1 e P2: `3-5 IDLE`. Médias: 4,00 / 1,00 / 1,00.

**caso_3:** Sem IDLE no meio (a fila enche antes da CPU ficar livre). Médias: 11,80 / 7,20 / 7,20.

Se no dia da apresentação o arquivo de entrada vier com outro nome ou outro `n`, o fluxo é o mesmo: só passar o caminho certo no `./scheduler`.

## Na apresentação sem internet

Vale treinar: explicar em uma frase o FCFS, desenhar o Gantt no quadro a partir dos números, e saber a diferença entre **espera** (fila) e **resposta** (até a primeira execução — no FCFS sem IDLE antes do processo, resposta e “tempo na fila até começar” coincidem com o que o código calcula).

---

Qualquer dúvida de sintaxe C++, a folha que a prof liberou é só pra isso; o raciocínio do escalonamento é o que costuma cair na conversa.
