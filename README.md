**Descripcion basica del proyecto:**

Consiste principalmente en un programa que lee de un archivo (list_ids.txt) una gran cantidad de ids, valores y strings aleatorios. Una vez leidos todos las entradas del archivo, los procesa mediante una llamada a una API "falsa" cuya funcionalidad es inprimir la informacion en pantalla en un formato similar a JSON. Despues de pasar por la API, el programa escribe las lineas obtenidas en un archivo de logs donde indica que thread procesó cada linea.

El objetivo principal es estudiar y mostrar los distintos comportamientos del programa al usar procesamiento paralelo, manejo de threads, procesos y tareas CPU intensivas.

**Regiones Criticas:**

La region critica del proceso se define como aquella parte del programa donde existe una lucha constante por los recursos entre los threads, de la manera en como esta construido el proyecto se encuentran dos regiones criticas.

<img width="860" height="284" alt="Captura de Tela (83)" src="https://github.com/user-attachments/assets/314b26e3-ba31-4c9a-a5f6-e3f1b2f1c050" />
<img width="732" height="116" alt="Captura de Tela (84)" src="https://github.com/user-attachments/assets/145c5ed1-ae17-4246-93d6-763ecbb0d492" />

**Pruebas de estres:**

Para observar la variacion del comportamiento fueron medidas las ejecuciones del programa ajustando el numero de threads disponibles y de lineas a ser procesadas. La primera ronda de experimentos fue ejecutada con un archivo de 1.000.000 de lineas y de 1 a 5 threads disponibles:

Tests: 1.000.000 lineas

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
  Average: 8.5322 seconds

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
  Average: 10.0123 seconds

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
  Average: 9.9076 seconds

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
  Average: 10.1220 seconds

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
  Average: 10.3246 seconds

  **Resultados:**

Se observa claramente un patron inesperado: al aumentar el numero de threads, la performance del proceso no parece mejorar en nada, de hecho empeora y se estanca. El motivo por el cual sucede es debido a un detalle fundamental de como está escrito el programa: La tarea está limitada por la E/S (I/O bound), no por la CPU. El rendimiento del programa está limitado por la velocidad del hardware, específicamente el disco (SSD), haciendo que pase casi todo el tiempo esperando a que el disco lea list_ids.txt y escriba en log.txt.

Para "corregir" este comportamiento se agrega una nueva funcion que obliga al programa a ser una tarea limitada por la CPU (CPU bound), ya que estas tareas se benefician de múltiples subprocesos, asi se pueden usar varios núcleos de CPU para realizar cálculos en paralelo.

<img width="974" height="672" alt="Captura de Tela (85)" src="https://github.com/user-attachments/assets/ae91046c-e5f5-45d9-a54e-4025211cecc1" />

**Pruebas de Estres 2:**

Tests: 10.000 lineas (CPU bound)

1 Thread:
	
	44.2865 seconds
	43.6728 seconds
	43.9084 seconds
	43.9550 seconds
	43.9880 seconds
  Average: 43.9621 seconds

2 Threads:

	23.2176 seconds
	23.4667 seconds
	23.9897 seconds
	23.8129 seconds
	23.2984 seconds
  Average: 23.5571 seconds

3 Threads:

	17.5552 seconds
	16.2086 seconds
	16.2114 seconds
	16.8529 seconds
	16.2010 seconds
  Average: 16.6058 seconds

4 Threads:

	12.6334 seconds
	12.6417 seconds
	12.6541 seconds
	12.6246 seconds
	12.5119 seconds
  Average: 12.6131 seconds

5 Threads:

	10.6001 seconds
	10.5576 seconds
	10.5045 seconds
	10.5743 seconds
	10.5441 seconds
  Average: 10.5561 seconds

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

Inmediatamente se observa un resultado completamente diferente, conforme se incrementa el numero de threads disponibles, el rendimiento mejora considerablemente. Analizando la mejora del rendimiento utilizando una métrica estándar llamada Speedup, que se calcula como Tiempo(1 thread) / Tiempo(N threads).

1 Thread 43,9621s 1,00x Speedup (base)  100 % Eficiencia

2 Threads 23,5571s 1,87x Speedup 93,5 % Eficiencia

3 Threads 16,6058s 2,65x Speedup 88,3 % Eficiencia

4 Threads 12,6131s 3,48x Speedup 87,0 % Eficiencia

5 Threads 10,5561s 4,17x Speedup 83,4 % Eficiencia

6	Threads 9.2223s	4.77x Speedup	79.5% Eficiencia

7	Threads 8.1734s	5.38x Speedup	76.9% Eficiencia

8	Threads 7.4984s	5.86x Speedup	73.3% Eficiencia

9	Threads 7.4929s	5.87x Speedup	65.2% Eficiencia

10 Threads	7.4792s	5.88x Speedup	58.8% Eficiencia

Observando la tabla, se entiende que:
**Escalado casi lineal:** La aceleración es casi perfectamente lineal hasta 4 hilos. Con 2 hilos, la tarea se completa en casi la mitad del tiempo (1,87 veces más rápido). Con 4 hilos, la tarea se completa en casi una cuarta parte del tiempo (3,48 veces más rápido).
**Nuevo bottleneck:** En las pruebas anteriores, centradas en la E/S, el disco era el cuello de botella. Ahora, la CPU es el cuello de botella, y al añadir más threads, se proporcionan más recursos de CPU (núcleos) para abordar el problema, lo que se traduce en un aumento considerable del rendimiento.
**Estancamento:** Respecto al speedup de 4 a 5 threads se obtuvo una aceleración adicional de 0,69x (4,17x - 3,48x), siendo menor que las ganancias observadas anteriormente. Curiosamente con esta informacion se puede inferir empiricamente sobre el hardware del procesador ya que significa que se ha alcanzado el límite de núcleos físicos. Si se tiene una CPU de 4 núcleos, el quinto subproceso debe compartir un núcleo con uno de los otros, lo que provoca cambios de contexto y una mejora del rendimiento inferior a la ideal. Incrementando hasta 10 threads el rendimiento continúa mejorando notablemente hasta los 8 threads. Cada nuevo subproceso que se añade puede encontrar un recurso de CPU disponible (un núcleo o un procesador lógico) para realizar su trabajo, lo que resulta en un tiempo de finalización general más rápido. Despues del 8vo thread el tiempo de ejecución es prácticamente idéntico, el programa deja de acelerarse. Esta es una señal de que se han saturado todos los núcleos de CPU disponibles. 

Al ejecutar 8 threads, es probable que los 8 núcleos lógicos esten al 100% y al añadir un noveno thread, no queda ningún núcleo libre para su ejecución, en este caso ahora debe compartir un núcleo con uno de los otros 8 threads. El sistema operativo debe realizar cambios de contexto: pausar un hilo para permitir que otro se ejecute durante unos milisegundos. Este cambio de contexto añade una sobrecarga que anula cualquier posible beneficio de tener un hilo adicional.

Basandose en esta información adicional sobre los threads, se puede inferir que el procesador debe tener al menos 4 núcleos y permitir 8 threads de ejecucion.

<img width="654" height="524" alt="Captura de Tela (86)" src="https://github.com/user-attachments/assets/13e7f77f-401d-4aac-9c3f-4b45f24d0e19" />

Lo cual es 100% acertado.


