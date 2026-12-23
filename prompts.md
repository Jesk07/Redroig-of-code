- Buenas, tenemos que hacer el dia 1 del advent of code q hemos deducido que se trata de una tabla Hash.  La cosa es que no se si estamos en lo correcto: hemos pensado enn ver que numero esta en el vcector irnos al indice de ese numero y añadir un nodo de valor 1. Al final, contamos el total de cada numero y comparamos para ver cual es el mayor

Vais bien encaminados en lo importante: usar la tabla hash para contar cuántas veces aparece cada número. Pero hay dos cosas que yo cambiaría, y otra que conviene que me confirméis.

1. ¿Qué día 1 es?

En la carpeta no encuentro el enunciado. Si es el AoC 2024, día 1 (dos columnas de números), la parte 2 no pide quedarse con el número que más se repite. Pide esto:

Para cada número de la lista izquierda, multiplícalo por las veces que aparece en la lista derecha, y suma todos esos resultados.

Entonces el plan sería:

Recorréis la lista derecha y vais contando en la tabla cuántas veces sale cada número.
Recorréis la lista izquierda y, por cada número x, sumáis x * cuenta(x). Si x no está en la tabla, su cuenta es 0.

Si vuestro enunciado es otro, pasádmelo y lo revisamos.

2. No metáis un nodo por cada vez que aparece el número

Si añadís un nodo de valor 1 por cada aparición, la cubeta crece con cada repetición y al final tenéis que volver a recorrerla para contar. Lo normal en una tabla hash es guardar una sola entrada por número: la clave es el número y el valor es cuántas veces ha salido. Si el número ya está, sumáis 1 a su valor. Si no está, lo insertáis con valor 1.
Si me pasáis el enunciado o el archivo de entrada, os ayudo a montar el main que lee las dos columnas.

es el aoc 2026--- Day 1: Dusty Shed ---
"So, you know how we've been having such bad weather?" The Elf's hat is almost blown off her head as she leads you further into the outskirts of the North Pole complex. "The planes haven't been able to fly for a while, which means we're getting quite low on supplies. If we don't get new parts soon, we won't have time to make all the presents for Christmas!"
She leads you around a corner and toward a building you've never been inside. "Of course, we haven't always used planes." You almost trip over a long piece of metal as she slowly pushes open a rusty door on the side of the building. It takes your vision a few moments to adjust to the darkness; at first, all you can make out is dust and cobwebs.
"That brings us to our backup plan." You finally manage to resolve the large machine in the middle of the room: it's a giant Christmas train! Elves are hurriedly cleaning, organizing, loading, and otherwise preparing the train for immediate departure.
The Elf carefully leads you through the chaos. "There's an old rail network that reaches enough of the important facilities near here to get us what we need, if you're quick." Clearly, the Elves have already decided that you will be going on this mission.
To save Christmas, the Elves need you to return with the supplies they need by December 12th.
Collect stars by solving puzzles. Two puzzles will be made available on each day; the second puzzle is unlocked when you complete the first. Each puzzle grants one star. Good luck!
There are only six more types of things that the Elves need to find and load on the train before it can depart. All of the crates, tanks, boxes, and bins are labeled with the ID number of the type of thing they contain; the Elves have even found a list of each container's ID number (your puzzle input) for you to reference.
Unfortunately, although there was clearly a careful inventory management system at work here once, those records seem to have been lost, and so nobody remembers what each ID actually means.
You approach a group of Elves searching for the contraptions, gizmos, and apparatuses. They have had no luck searching through the hundreds of crates, but one of the Elves seems to recall that they used to have a lot of apparatuses and gizmos and contraptions.
Maybe there's a faster way to find what they're looking for: identify the three most common IDs in the list. For example:

57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
In this list, the three most common IDs are 76, 57, and 43. Surely, these are the IDs for the gizmos, contraptions, and apparatuses! (Multiplying these IDs together gives 186276.)
Analyze your list of IDs. What do you get if you multiply together the three IDs which appear most often?

Sí, vuestra idea es correcta: es contar frecuencias con una tabla hash y quedarse con los 3 IDs que más se repiten. Lo he comprobado con el ejemplo:

ID	veces
57	6
43	5
76	4
78	3
45	2
55	1
57 × 43 × 76 = 186276, que coincide con lo que dice el enunciado.

Lo único que cambiaría es cómo guardáis las cuentas.

1. Una entrada por ID, con un contador
No añadáis un nodo de valor 1 cada vez que sale un número. Guardad una sola entrada por ID, con clave "57" y valor 6. Si el ID ya está en la tabla, le sumáis 1. Si no está, lo insertáis con valor 1. Así no tenéis que recontar nada al final.

2. El problema real: la tabla no se puede recorrer
Vuestra HashTable no tiene forma de sacar todas sus claves para comparar las cuentas. Lo más sencillo es guardar aparte una lista de IDs distintos: cada vez que insertáis un ID nuevo, lo añadís también a un vector. Al final recorréis ese vector y buscáis la cuenta de cada ID en la tabla.

Pero la cosa es imagina que tnemos valores que llegan hasta 1000 por ejemplo el 720, hacemos mopdulo diez por ejemplo para que lo q es la tabla hash tenga 10 posiciones, la cosa es  queremos guardar cada numero que nos encontrwmos en el vector de input en una posicion del 0 al 9 pero entonces el numero de nodos seria muy grande y tardariamos e nn recorrerlos y al reves si la tabla hash es muy grande habra menos nodos o incluso solo 1 por indice pero tardamos en recoorer tooda la tabla

Es el compromiso típico de las tablas hash, y lo habéis visto bien. Hay dos ideas que lo resuelven.

1. Con contadores, los nodos son los IDs distintos, no las líneas

Si cada ID tiene un único nodo con su contador, el número de nodos es el número de IDs distintos. No depende de cuántas líneas tenga el input. Aunque el input tenga 100.000 líneas, si los IDs van de 0 a 1000 nunca habrá más de 1001 nodos en total.

Con módulo 10 serían unos 100 nodos por cubeta. Cada inserción recorre de media unos 50, así que 100.000 líneas × 50 son unos 5 millones de comparaciones. Eso tarda milisegundos.

2. Recorrer la tabla entera al final se hace una sola vez

Contar exige una búsqueda por cada línea del input, y ese coste se repite muchas veces. Recorrer la tabla al final para sacar el top 3 se hace una vez. Aunque la tabla tenga 1009 posiciones, son 1009 pasos, que no es nada.

Por eso lo que conviene minimizar es lo que se repite, es decir, la longitud de las cubetas. La regla habitual es:

capacidad ≈ número de claves distintas, y mejor un número primo.

Con eso cada cubeta tiene de media 1 nodo, cada búsqueda es O(1) y el recorrido final es O(capacidad + n), una sola vez.

capacidad	nodos por cubeta (1000 IDs distintos)	coste por línea	recorrido final
10	~100	lento	10 pasos
1009	~1	O(1)	~2000 pasos
1.000.000	~0	O(1)	1.000.000 pasos y mucha memoria

El punto bueno está en el medio, con una capacidad del orden de los IDs distintos.

Además, con el vector<string> ids del esqueleto ni siquiera hace falta recorrer la tabla. Solo recorréis los IDs que existen, así que podéis poner una tabla grande sin pagar nada al final.

void leer_vector(const string& filename, vector<int>& v){
    ifstream file(filename,ios::in);
    if(!file.is_open()){
        throw runtime_error("Error opening file");
    }
    int num;
    int mn = INT_MIN;
    int mx = INT_MAX;
    while(file >> num){
        v.push_back(num);
        mn = min(mn,num);
        mx = max(mx,num);

    }
}llevo esto

Vais bien. Lo de leer el archivo, comprobar que se abre y guardar en v está correcto. Pero hay dos fallos con mn y mx.

Fallo 1: los valores iniciales están al revés
int mn = INT_MIN;   // ❌
int mx = INT_MAX;   // ❌

INT_MIN es el número más pequeño que existe, así que min(INT_MIN, num) siempre devuelve INT_MIN y mn no cambia nunca. Con mx pasa lo mismo. Tiene que ser al revés:

int mn = INT_MAX;   // ✅ cualquier número será menor
int mx = INT_MIN;   // ✅ cualquier número será mayor
Fallo 2: mn y mx se pierden al salir de la función

Son variables locales y desaparecen al terminar leer_vector, así que el main nunca las ve. Para que el main las reciba, pasadlas por referencia, igual que hacéis con v:

git set config

En git el comando es git config, no git set config.

Para poner vuestro nombre y correo en todos los repositorios del ordenador:

git config --global user.name "Tu Nombre"
git config --global user.email "tu@correo.com"

Si quitáis --global, solo se aplica al repositorio en el que estéis.

Para ver la configuración actual:

git config --list

Ahora mismo en este repo el usuario es Jesk07.

Si buscabais otra cosa, como el editor o el nombre de la rama por defecto, decidme qué queréis configurar.

git remote add

git remote add conecta vuestro repositorio local con uno en GitHub:

git remote add origin https://github.com/USUARIO/REPO.git

origin es el nombre que se le da al remoto, y es el habitual.

He mirado vuestros dos repos:

PRA_lab ya tiene origin apuntando a https://github.com/Jesk07/PRA_2627_P2.git. Si hacéis git remote add origin ahí, dará el error remote origin already exists. Para cambiar a dónde apunta, usad:
git remote set-url origin https://github.com/USUARIO/REPO.git
Redroig_of_Code es un repo de git pero no tiene ningún remoto. Para subirlo:
Cread un repositorio vacío en GitHub, sin README.
Desde la carpeta Redroig_of_Code, conectadlo poniendo la URL de ese repo:
git remote add origin https://github.com/Jesk07/NOMBRE_DEL_REPO.git
Subid la rama main y dejadla enlazada con el remoto:
git push -u origin main

Si vuestra rama se llama master, poned master en lugar de main.

Para ver qué remotos tiene un repo:

git remote -v

borrar el git remote

Para borrar un remoto:

git remote rm origin

git remote remove origin hace lo mismo. Hay que ejecutarlo dentro de la carpeta del repo.

De vuestros dos repos, el único que tiene remoto es PRA_lab, con origin apuntando a https://github.com/Jesk07/PRA_2627_P2.git. Redroig_of_Code no tiene ninguno, así que ahí el comando daría error.

Borrar el remoto no borra nada de GitHub ni de vuestros archivos. Solo quita la conexión en vuestro repo local, y podéis volver a añadirla con git remote add.

¿Queréis que lo borre yo en PRA_lab?

borrar archivos de mi repositiorio

¿Qué archivos queréis borrar, y de qué repo, PRA_lab o Redroig_of_Code? Mientras me lo decís, estas son las opciones.

Borrar del repo y también del disco:

git rm archivo.cpp

Para una carpeta entera, añadid -r:

git rm -r carpeta/

Quitarlo del repo pero dejarlo en vuestro ordenador. Es útil para ejecutables, .gch o archivos que no deberían estar en GitHub:

git rm --cached archivo

Con -r funciona también para carpetas:

git rm -r --cached bin/

Después, en los dos casos, guardad el cambio y subidlo:

git commit -m "Borrar archivos"
git push

Si estáis pensando en borrar practica1/github_key.txt porque tiene una clave dentro, quitarlo del repo no basta. Seguiría en el historial de commits, así que tendríais que revocar esa clave en GitHub y crear una nueva. No lo he abierto. Si es eso, decídmelo y os explico los pasos.

Decidme qué archivos son y os doy los comandos exactos, o los borro yo si queréis.

haz el gitignore y commit sustituyendo lo q hay en mi repo Jesk07 por las carpetas con los ficheros q hay dentro ahora mismo en mi pc

El remoto es Jesk07/Redroig-of-code en master, igual que el repo local, así que hago un push normal sin forzar. Me cambio a master para crear el .gitignore y hacer el commit.

Quedan dentro el código, los headers, los inputs y los Makefiles. Los ejecutables y los .swp de Vim quedan fuera. Hago el commit y lo subo:

El commit está hecho en local, pero el push no se ha subido: GitHub pide usuario y contraseña (token), y yo no puedo meter credenciales. Lo tenéis que lanzar vosotros desde vuestro terminal.

Lo que ya está hecho, en la rama master en local:

.gitignore con bin/, *.o, *.gch, *.pch, *.swp, *.swo y los ejecutables Day1/Day_1, Day5/day5 y Day8/main. 
