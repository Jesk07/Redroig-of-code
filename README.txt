Se entregan los días 1, 5 y 8.

Día 1: Tablas Hash
Día 5: Grafos
Día 8: Árboles binarios

En los ejecutables se debe adjuntar la entrada input en un fichero que se pase como argumento en la llamada.

DIA 1 -> TABLAS HASH

- Técnicas y estructuras de datos utilizadas:
Para resolver el problema del día 1 hemos creado una clase Contador que facilita el conteo de los números y el cálculo de los resultados.

Hemos utilizado una tabla hash para almacenar los números y la cantidad de veces que aparecen en el fichero de entrada. Para resolver las 
colisiones de la tabla hash utilizamos encadenamiento mediante listas enlazadas.

Una vez contadas las apariciones de cada número, almacenamos las entradas de la tabla en un vector y las ordenamos según su frecuencia. 
En caso de empate, utilizamos el valor numérico de las claves como criterio de desempate.

De esta forma, podemos obtener el producto de los tres números más frecuentes y el producto de los tres números menos frecuentes.

-Motivación
Hemos elegido este problema porque nos ha parecido una buena oportunidad para aplicar las estructuras que hemos trabajado en clase.
También nos ha interesado reutilizar y adaptar código que ya hemos utilizado anteriormente.

DIA 5 -> GRAFOS

-Técnicas y estructuras de datos utilizadas:
Para el día 2 hemos creado una clase Grafo que se encarga de leer los botones del fichero de entrada y generar los números que podemos
alcanzar a partir del número 0.

Cada botón realiza una operación sobre el número actual y a partir de las operaciones genera nuevos nodos.
La exploración se hace de forma recursiva mediante una búsqueda en profundidad.

Utilizamos una estructura árbol binarios de búsqueda para almacenar los números que ya se han visitado. Cuando se encuentra un número
nuevo se añade al árbol y se suma al resultado.

-Motivación:
Hemos elegido este problema porque nos ha parecido interesante aplicar los grafos y los árboles binarios de búsqueda en un mismo 
ejercicio, aprovechando las ventajas de cada estructura. Nos ha permitido practicar la recursividad y trabajar con la detección 
de elementos repetidos durante el recorrido.

DIA 8 -> ÁRBOLES BINARIOS 

-Técnicas y estructuras de datos utilizadas:
En el día 8 hemos utilizado una estructura de árbol binario mediante la clase BSNode, que nos permite almacenar cadenas de caracteres y tener dos hijos por cada nodo.

En cada iteración generamos dos nodos:
IZQUIERDO: almacena el fragmento invertido (mediante la función reverse).
DERECHO: almacena la cadena de nodo actual unida al fragmento invertido.

También hemos implementado un recorrido recursivo para liberar la memoria de todos los nodos al destruir el árbol.

-Motivación personal:
Hemos elegido este porque nos parece interesante combinar las cadenas de caracteres con las estructuras de árboles binarios.
Por otro lado, hemos podido reutilizar nuestra implementación de los nodos binarios, adaptándola a un problema en el que los 
nodos almacenan cadenas de caracteres en lugar de números.

DECLARACIÓN DE LA IA:

Se han usado herramientas de IA (claude y gemini) con el fin de entender y aprender sobre los problemas propuestos además de ayudarnos a elegir entre las diferentes opciones y métodos de resolución. En general nuestro uso se ha basado en explicarle nuestra idea a la IA, comentar sobre posibles optimizaciones y corregir pequeños matices de código. Se pueden ver todas las conversaciones en el fichero prompts.md.
Consideramos que el uso que le hemos dado a la IA ha sido adecuado para hacer este trabajo ya que hemos sido capaces de resolver problemas de mayor dificultad con gratitud.

