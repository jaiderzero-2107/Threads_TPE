**Descrição básica do projeto:**

Consiste principalmente em um programa que lê um grande número de IDs, valores e strings aleatórios de um arquivo (list_ids.txt). Após a leitura de todas as entradas do arquivo, ele as processa chamando uma API "falsa" cuja função é exibir as informações na tela em um formato semelhante a JSON. Após passar pela API, o programa grava as linhas obtidas em um arquivo de log, indicando qual thread processou cada linha.

O objetivo principal é estudar e demonstrar os diferentes comportamentos do programa ao usar processamento paralelo, gerenciamento de threads, processos e tarefas com uso intensivo de CPU.

**Regiões Críticas:**

A região crítica do processo é definida como a parte do programa onde existe uma disputa constante por recursos entre as threads. Da forma como o projeto é construído, existem duas regiões críticas.

<img width="860" height="284" alt="Captura de Tela (83)" src="https://github.com/user-attachments/assets/314b26e3-ba31-4c9a-a5f6-e3f1b2f1c050" />
<img width="732" height="116" alt="Captura de Tela (84)" src="https://github.com/user-attachments/assets/145c5ed1-ae17-4246-93d6-763ecbb0d492" />

**Teste de Estresse:**

Para observar variações comportamentais, as execuções do programa foram medidas ajustando o número de threads e linhas disponíveis a serem processadas. A primeira rodada de experimentos foi executada com um arquivo de 1.000.000 de linhas e de 1 a 5 threads disponíveis:

Tests: 1.000.000 linhas

1 Thread:

	8.4344 seconds
	8.6091 seconds
	8.2918 seconds
	8.4210 seconds
	8.3082 seconds
	8.5937 seconds
	8.3089 seconds
	8.6686 seconds
	8.8190 seconds
	8.8669 seconds
  Media: 8.5322 seconds

2 Threads:

	10.0079 seconds
	9.9825 seconds
	10.0351 seconds
	10.0108 seconds
	10.1094 seconds
	10.3162 seconds
	9.8686 seconds
	10.0251 seconds
	9.9879 seconds
	9.8752 seconds
	9.9166 seconds
  Media: 10.0123 seconds

3 Threads:

	9.9385 seconds
	9.8764 seconds
	10.5058 seconds
	9.9587 seconds
	9.9038 seconds
	9.8558 seconds
	9.7526 seconds
	9.8237 seconds
	9.8981 seconds
	9.7140 seconds
	9.7558 seconds
  Media: 9.9076 seconds

4 Threads:

	10.0827 seconds
	10.0286 seconds
	10.0163 seconds
	10.0299 seconds
	10.1831 seconds
	10.1688 seconds
	10.1728 seconds
	10.1534 seconds
	10.1779 seconds
	10.0488 seconds
	10.2793 seconds
  Media: 10.1220 seconds

5 Threads:

	10.3023 seconds
	10.2686 seconds
	10.7767 seconds
	10.2402 seconds
	10.3410 seconds
	10.2261 seconds
	10.2741 seconds
	10.2961 seconds
	10.2296 seconds
	10.3512 seconds
	10.2645 seconds
  Media: 10.3246 seconds

**Resultados:**

Um padrão inesperado é claramente observado: à medida que o número de threads aumenta, o desempenho do processo não parece melhorar em nada; na verdade, ele piora e trava. Isso ocorre devido a um detalhe na escrita do programa: a tarefa é limitada à E/S (I/O bound), não à CPU. O desempenho do programa é limitado pela velocidade do hardware (disco SSD), fazendo com que ele gaste quase todo o tempo esperando que o disco leia o arquivo list_ids.txt e grave o arquivo log.txt. Para "corrigir" esse comportamento, uma nova função é adicionada, forçando o programa a ser uma tarefa limitada à CPU (CPU bound), já que essas tarefas se beneficiam de múltiplas threads, permitindo que múltiplos núcleos de CPU sejam usados ​​para realizar cálculos em paralelo.

<img width="974" height="672" alt="Captura de Tela (85)" src="https://github.com/user-attachments/assets/ae91046c-e5f5-45d9-a54e-4025211cecc1" />

**Teste de Estresse 2:**

Tests: 10.000 linhas (CPU bound)

1 Thread:
	
	44.2865 seconds
	43.6728 seconds
	43.9084 seconds
	43.9550 seconds
	43.9880 seconds
  Media: 43.9621 seconds

2 Threads:

	23.2176 seconds
	23.4667 seconds
	23.9897 seconds
	23.8129 seconds
	23.2984 seconds
  Media: 23.5571 seconds

3 Threads:

	17.5552 seconds
	16.2086 seconds
	16.2114 seconds
	16.8529 seconds
	16.2010 seconds
  Media: 16.6058 seconds

4 Threads:

	12.6334 seconds
	12.6417 seconds
	12.6541 seconds
	12.6246 seconds
	12.5119 seconds
  Media: 12.6131 seconds

5 Threads:

	10.6001 seconds
	10.5576 seconds
	10.5045 seconds
	10.5743 seconds
	10.5441 seconds
  Media: 10.5561 seconds

6 Threads:

	9.2223 seconds

7 Threads:

	8.1734 seconds

8 Threads:

	7.4984 seconds

9 Threads: 

	7.4929 seconds

10 Threads:

	7.4792 seconds

**Resultados 2:**

Imediatamente, um resultado completamente distinto é observado: à medida que o número de threads disponíveis aumenta, o desempenho melhora. Usando uma métrica padrão chamada Speedup, que é calculada como Tempo(1 thread) / Tempo(N threads), observamos que:

1 Thread 43,9621s, 1,00x Speedup (base), 100 % Eficiência

2 Threads 23,5571s, 1,87x Speedup, 93,5 % Eficiência

3 Threads 16,6058s, 2,65x Speedup, 88,3 % Eficiência

4 Threads 12,6131s, 3,48x Speedup, 87,0 % Eficiência

5 Threads 10,5561s, 4,17x Speedup, 83,4 % Eficiência

6 Threads 9.2223s, 4.77x Speedup, 79.5% Eficiência

7 Threads 8.1734s, 5.38x Speedup, 76.9% Eficiência

8 Threads 7.4984s, 5.86x Speedup, 73.3% Eficiência

9 Threads 7.4929s, 5.87x Speedup, 65.2% Eficiência

10 Threads	7.4792s, 5.88x Speedup, 58.8% Eficiência

O aumento de velocidade é quase perfeitamente linear até 4 threads. Com 2 threads, a tarefa é concluída em quase metade do tempo (1,87 vezes mais rápido). Com 4 threads, a tarefa é concluída em quase um quarto do tempo (3,48 vezes mais rápido). Além disso, em testes anteriores focados em E/S, o disco era o bottleneck; agora, a CPU é o novo bottleneck. Ao adicionar mais threads, mais recursos de CPU (núcleos) ficam disponíveis para resolver o problema, resultando em um aumento significativo de desempenho.

Em relação ao aumento de velocidade de 4 para 5 threads, obteve-se um aumento de velocidade adicional de 0,69x (4,17x - 3,48x), inferior aos ganhos observados anteriormente. Curiosamente, com essas informações, é possível tirar inferências empíricas sobre o hardware do processador, pois isso significa que o limite do núcleo físico foi atingido. Com uma CPU de 4 núcleos, a quinta thread deve compartilhar um núcleo com uma das outras, o que causa trocas de contexto e uma melhoria de desempenho abaixo do ideal. Aumentando para 10 threads, o desempenho continua a melhorar significativamente até 8 threads. Cada nova thread adicionada pode encontrar um recurso de CPU disponível (um núcleo ou um processador lógico) para executar seu trabalho, resultando em um tempo de conclusão geral mais rápido. Após a 8ª thread, o tempo de execução é praticamente idêntico; o programa para de acelerar, indicando que todos os núcleos de CPU disponíveis foram saturados.

Ao executar 8 threads, todos os 8 núcleos lógicos provavelmente estarão com 100% da capacidade e ao adicionar uma nona thread, não há núcleos livres para execução. Nesse caso, ela deve compartilhar um núcleo com uma das outras 8 threads. O sistema operacional deve realizar trocas de contexto: pausar uma thread para permitir que outra seja executada por alguns milissegundos. Essa troca de contexto adiciona uma sobrecarga que anula qualquer benefício potencial de ter uma thread adicional.

Com base nessas informações adicionais sobre os threads, pode-se inferir que o processador deve ter pelo menos 4 núcleos e permitir 8 threads de execução.

<img width="654" height="524" alt="Captura de Tela (86)" src="https://github.com/user-attachments/assets/13e7f77f-401d-4aac-9c3f-4b45f24d0e19" />

O que é 100% preciso.


