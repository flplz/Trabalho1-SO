# Resumo pra gente apresentar (T1 SO — escalonador)

Galera, segue o que a prof cobra e o que o programa faz, pra ninguém ficar perdido na terça.

## O pedido em uma frase

Ler os processos do `.txt`, ordenar por **tempo de chegada** (empate = ordem do arquivo), rodar **FCFS**, imprimir o **Gantt** no `saida.txt` e as métricas + médias.

## FCFS (fila simples)

- Primeiro que chega é o primeiro a usar a CPU, até acabar o tempo de CPU dele (`cpu`).
- Não tem preempção: não existe “P2 interromper P1 no meio”.
- Se ninguém está pronto ainda, o Gantt mostra **IDLE** entre um processo e outro (ex.: caso 2: P1 termina no 3, P2 só chega no 5 → fica `3-5 IDLE`).

## O que cada número da saída significa (pra explicar na lousa)

- **Término:** instante em que o processo termina de rodar na CPU.
- **Retorno (turnaround):** do instante que ele **chegou** até **terminar** → `término - chegada`.
- **Espera:** quanto tempo ele ficou **esperando na fila** (sem usar CPU) → `retorno - burst` = `retorno - cpu`.
- **Resposta:** quanto tempo desde a **chegada** até a **primeira vez** que ele começou a rodar → `primeira_execucao - chegada`.

No FCFS, se o processo não pegou IDLE antes de começar, a “resposta” é exatamente o tempo que ele esperou até a primeira fatia de CPU (que aqui é o burst inteiro de uma vez só).

## Como rodar no PC de alguém

```bash
cd "Arquivo Comprimido"
g++ scheduler.cpp -o scheduler
./scheduler caso_1.txt saida.txt
cat saida.txt
```

No dia provavelmente o arquivo não vai se chamar `caso_1.txt`; é só trocar o primeiro argumento.

## Ordem da tabela RESULTADOS

O código ordena os processos por **chegada** antes de calcular tudo. A tabela sai nessa ordem (não necessariamente P1, P2, P3… como no papel se a chegada fosse outra).

## Trechos pra falar na apresentação (bem direto)

1. “Usamos FCFS porque é não preemptivo e a ordem é só a de chegada.”
2. “O Gantt lista cada intervalo contínuo: ou um processo rodando ou IDLE.”
3. “Retorno mede o sofrimento total no sistema; espera mede só a fila; resposta mede o tempo até começar a rodar.”

## Casos que a prof mandou (pra treinar de cabeça)

- **Caso 1:** quatro processos encostados no tempo, sem IDLE no meio.
- **Caso 2:** tem buraco entre P1 e os outros — é o que testa se a gente lembra do IDLE.
- **Caso 3:** cinco processos, fila sempre ocupada depois do início.

Se alguém quiser conferir número por número, abre o `README.md` na pasta pai: lá tem as médias e o Gantt esperado dos três casos.

Boa sorte na terça — qualquer coisa a gente alinha antes.
