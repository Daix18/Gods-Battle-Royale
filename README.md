# Gods-Battle-Royale
Proyecto de juego battle royale en C++

## Índice
- [Introducción](#introducción)
- [Cómo compilar y ejecutar](#cómo-compilar-y-ejecutar)
- [Estructura del proyecto](#estructura-del-proyecto)
- [Documentación de clases](#documentación-de-clases)
  - [God](#god)
  - [Tool](#tool)
  - [PassiveEffects](#passiveeffects)
  - [AttackPassive](#attackpassive)
  - [DefensivePassive](#defensivepassive)
  - [InvisiblePassive](#invisiblepassive)
  - [Game](#game)
- [Library (estructuras de datos y funciones auxiliares)](#library-estructuras-de-datos-y-funciones-auxiliares)
- [Programa principal](#programa-principal)

---

## Introducción

God Battle Royale es un juego por consola de combates por turno con temática de dioses de distintas mitologías. Hay 10 dioses diferentes jugables, cada uno con sus propias estadísticas, y se pueden elegir distintas herramientas para los combates.
El objetivo del juego es ser el último dios en pie, convirtiéndote en el dios más poderoso de todos.
<p align="center">
  <img src="images/zeus.png" alt="Pantalla de selección de dios: Zeus, dios del rayo" width="25%">
  <img src="images/tridente.png" alt="Pantalla de selección de herramienta: Tridente Divino, +20 de defensa en el próximo turno" width="25%">
</p>
<p align="center"><em>Selección de dios y de herramienta</em></p>

<p align="center">
  <img src="images/combate_1.png" alt="Combate Zeus contra Hades: elección de piedra, papel o tijeras" width="25%">
  <img src="images/combate_2.png" alt="Resultado de la ronda: Zeus elige Piedra, Hades elige Papel y Zeus pierde vida" width="25%">
</p>
<p align="center"><em>Combate entre Zeus y Hades: elección de acción y resultado de la ronda</em></p>

### Reglas del juego
- Cada dios tiene 2 vidas al empezar el juego. Las vidas se pierden al perder un combate. La segunda derrota elimina al dios del juego.
- Cada dios tiene unas estadísticas base de ataque, defensa y vida, que se pueden modificar con herramientas y efectos pasivos.
- Cada dios empieza con una sola herramienta al princpio del juego.
- A medida que los dioses ganan combates, reciben nuevas herramientas.

### Sistema de combate
Cada combate se juega al estilo piedra-papel-tijeras, donde cada dios elige una de las tres posibles acciones. El ganador del piedra-papel-tijeras ataca al perdedor, mientras que ambos dioses reciben daño en caso de empate.
Los combates se juegan por turnos, y cada dios puede elegir una herramienta de su inventario antes de cada turno, que modifica sus estadísticas para ese turno. El combate acaba cuando uno de los dioses muere, y el ganador recibe una nueva herramienta.

---

## Cómo compilar y ejecutar
El juego se compila desde el archivo `Gods_BattleRoyale.cpp`, el ejecutable resultante es el juego listo para jugar.

---

## Estructura del proyecto

| Archivos |
|------|----------|
| `God.h` / `God.cpp` | 
| `Tool.h` / `Tool.cpp` | 
| `PassiveEffects.h` / `PassiveEffects.cpp` | 
| `AttackPassive.h` / `AttackPassive.cpp` | 
| `DefensivePassive.h` / `DefensivePassive.cpp` | 
| `InvisiblePassive.h` / `InvisiblePassive.cpp` | 
| `Game.h` / `Game.cpp` | 
| `Library.h` / `Library.cpp` | 
| `Gods_BattleRoyale.cpp` | 

---

## Documentación de clases

---

### God
**Descripción:**
Clase que actúa como player y como enemigo, guardando estadísticas, multiplicadores, herramientas e inventario. Se encarga de luchar contra otros dioses y comunicarse con otras clases como Tool y Game, haciendo que no se duplique código.

#### Atributos

| Nombre | Tipo | Acceso | Descripción |
|--------|------|--------|-------------|
| `id` | `int` | `private` | Variable identificativa para cada dios. |
| `health` | `int` | `private` | Vida del dios. |
| `initialhealth` | `int` | `private` | Vida inicial del dios. |
| `damage` | `int` | `private` | Daño del dios. |
| `defense` | `int` | `private` | Defensa del dios. |
| `attackMultiplier` | `float` | `private` | Multiplicador de ataque del dios. |
| `defenseMultiplier` | `float` | `private` | Multiplicador de defensa del dios. |
| `healthMultiplier` | `float` | `private` | Multiplicador de vida del dios. |
| `name` | `string` | `protected` | Nombre del dios. |
| `tool` | `Tool` | `protected` | Herramienta que actual que tiene el dios. |
| `tools` | `vector<Tool>` | `protected` | Herramientas que lleva el dios. |

#### Funciones

##### 🔹 `God(string name, int id, int damage, int defense, int health, float attackMultiplier, float defenseMultiplier, float healthMultiplier, Tool tool)`
**Descripción:**
Constructor que recibe todos los datos del dios y los guarda en sus atributos, tool se inicializa en la lista de inicialización ya que solo tiene un constructor con parámetros. La vida se guarda usando el multiplicador de vida y ese valor se copia en initialhealth para que se pueda restaurar en la función resetStats.

##### 🔹 `void receiveDamage(int damagereceived)`
**Descripción:**
Función que se encarga de recibir el daño de otros dioses, teniendo en cuenta la defensa de las propiedades del dios, pasivas y herramientas. Asegurándose de no recibir un daño negativo.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `damagereceived` | `int` | Daño recibido de otros dioses. |

**Salida:** `void`

##### 🔹 `bool isAlive() const`
**Descripción:**
Función que comprueba si el dios esta vivo, es constante ya que no se modifica ningún valor, devolviendo solamente si es verdadero o falso.

**Entradas:** Ninguna.

**Salida:** `bool`

##### 🔹 `void attack(God& objective)`
**Descripción:**
Función que se encarga de los dioses ataquen a otro dios, teniendo en cuenta el daño de las propiedades del dios, pasivas y herramientas. Usando el valor de referencia de dios, llamando a la función de receiveDamage, donde le pasamos el daño calculado.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `objective` | `God&` | Referencia al dios objetivo, donde no se copia nada, así lo que se haga con objective, afecta al dios orignal. |

**Salida:** `void`

##### 🔹 `void setTool(const Tool& tool)`
**Descripción:**
Función que recibe la herramienta por referencia constante, así que no se copia al pasarla ni se puede modificar la original. Después se guarda una copia como herramienta equipada del dios

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `tool` | `const Tool&` | Herramienta que es constante, es la herramienta que se le añade al dios. |

**Salida:** `void`

##### 🔹 `void pickUpTool(const Tool& tool)`
**Descripción:**
Función que recoge la herramienta por referencia constante, que no copia al pasarla  ni puede modificar la original, comprueba mediante una función si el Dios ya tiene esa tool que va a coger, si es así, la guarda si no la tiene.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `tool` | `const Tool&` | Herramienta que es constante, es la herramienta que se va a guardar en el inventario. |

**Salida:** `void`

##### 🔹 `void swapTool(int numTool)`
**Descripción:**
Función que se encarga de intercambiar la herramienta con la que tiene el dios equipada, comprobando que la posición sea válida y menor que el tamaño del inventario de las herramientas. Si es correcto, se intercambia la herramienta usando una variable temporal.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `numTool` | `int` | Posición del inventario que el jugador elige, siendo 0 la primera, 1 la segunda. Así hasta el final del inventario. |

**Salida:** `void`

##### 🔹 `void showInfo() const`
**Descripción:**
Muestra diferentes estadísticas del dios. Como la vida, daño, defensa y herramienta equipada.

**Entradas:** Ninguna.

**Salida:** `void`

##### 🔹 `void resetStats()`
**Descripción:**
Función que resetea la vida de dios a su valor original.

**Entradas:** Ninguna.

**Salida:** `void`

##### 🔹 `int getId()`
**Descripción:**
Función que devuelve el id del dios.

**Entradas:** Ninguna.

**Salida:** `int`

##### 🔹 `string getName()`
**Descripción:**
Función que devuelve el nombre del dios.

**Entradas:** Ninguna.

**Salida:** `string`

##### 🔹 `int getHealth()`
**Descripción:**
Función que devuelve la vida del dios.

**Entradas:** Ninguna.

**Salida:** `int`

##### 🔹 `bool hasTool(const Tool& tool)`
**Descripción:**
Función que devuelve un booleano, comprueba que la herramienta ha cogido el dios, mediante el id de la herramienta se comprueba mediante la actual equipada y el inventario si ya la tiene. Devolviendo true si la tiene y false si no la tiene.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `tool` | `const Tool&` | Herramienta que es constante, es la herramienta que comprueba con la herramienta que tiene el dios si tiene el mismo id  |

**Salida:** `bool`


##### 🔹 `int getNumberOfTools()`
**Descripción:**
Función que devuelve la cantidad de herramientas que tiene el dios.

**Entradas:** Ninguna.

**Salida:** `int`

##### 🔹 `vector<string> getToolNames()`
**Descripción:**
Función que devuelve el nombre de las herramientas.

**Entradas:** Ninguna.

**Salida:** `vector<string>`

---

### Tool
**Descripción:**
Esta clase representa una herramienta que usa cada personaje, sea el usuario o los NPCs

#### Atributos

| Nombre | Tipo | Acceso | Descripción |
|--------|------|--------|-------------|
| `id` | `int` | `public` | Variable identificativa de cada tipo de herramienta. |
| `name` | `string` | `public` | Nombre de la herramienta. |
| `e` | `const PassiveEffects*` | `public` | Referencia como puntero a un objeto del tipo PassiceEffects(#passiveeffects). |
| `plusDefense` | `int` | `public` | Variable que altera el valor de la defensa del personaje que lleva la herramienta. |
| `plusAttack` | `int` | `public` | Variable que altera el valor del ataque del personaje que lleva la herramienta. |

#### Funciones

##### 🔹 `Tool(int id, string name, const PassiveEffects* e, int plusDefense, int plusAttack)`
**Descripción:**
Constructor de la clase.

##### 🔹 `int getId()`
**Descripción:**
Devuelve la variable id del objeto.

---

### PassiveEffects
**Descripción:**
Es la clase encargada de manejar los efectos pasivos que se le asignan a los objetos tipo Tool.

#### Atributos

| Nombre | Tipo | Acceso | Descripción |
|--------|------|--------|-------------|
| `id` | `int` | `private` | Variable identificadora. |
| `name` | `string` | `protected` | Nombre del efecto. |
| `value` | `int` | `protected` | Valor del efecto. |

#### Funciones

##### 🔹 `PassiveEffects(int id, string name, int value)`
**Descripción:**
Constructor de la clase.
##### 🔹 `virtual ~PassiveEffects()`
**Descripción:**
Destructor de la clase

##### 🔹 `virtual int damageDealt(int damage) const`
**Descripción:**
Función virtual que modifica el daño que inflige el dios al atacar. Por defecto lo devuelve sin cambios; las pasivas que afectan al ataque la sobrescriben.

##### 🔹 `virtual int damageReceived(int damage) const`
**Descripción:**
Función virtual que modifica el daño que recibe el dios al ser atacado. Por defecto lo devuelve sin cambios; las pasivas que afectan a la defensa la sobrescrieben.

##### 🔹 `virtual string getDescription() const = 0`
**Descripción:**
Función virtual pura (= 0) y constante que devuelve un string con la descripción de la pasiva, para que el menú la muestre. La base no la implementa, lo que obliga a cada hija a definir la suya y convierte a PassiveEffects en una clase abstracta: no se puede crear directamente, solo sus hijas.

##### 🔹 `virtual bool skipsRound() const`
**Descripción:**
Funcion virtual constante. La base es para que Game, que solo tiene un puntero a PassiveEffects, pueda preguntárselo a cualquier pasiva sin saber de qué tipo es, haciendo que se ejecute automitcamente la versión de la hija real (polimorfismo) 

##### 🔹 `int getId() const`
**Descripción:**
Devuelve el identificador del efecto pasivo.

---

### AttackPassive
**Hereda de:** `PassiveEffects`

**Descripción:**
Clase hija de PassiveEffects con el objetivo de ser una pasiva ofensiva: aumenta el daño que inflige el dios que la lleva, sumándole su value. 

#### Atributos
Hereda todos los atributos de `PassiveEffects`. No tiene atributos propios.

#### Funciones

##### 🔹 `AttackPassive(int id, string name, int value)`
**Descripción:**
El constructor no guarda nada propio de la clase hija, hereda las propiedades del padre.

##### 🔹 `int damageDealt(int damage) const override`
**Descripción:**
La funcion damageDealt sobreescribe al funcion de la clase padre y suma value al daño que se le pasa por referencia, devolviendo esa suma.

##### 🔹 `string getDescription() const override`
**Descripción:**
La funcion de getDescription convierte el value de la pasiva en un string, para poder mostrarlo en el menu y enseñar cuando ha aumentado su ataque con dicha herramienta.

---

### DefensivePassive
**Hereda de:** `PassiveEffects`

**Descripción:**
La clase hija DefensePassive de Passiveffects es una clase que tiene el objetivo de ser una pasiva defensiva: aumenta la defensa del dios que la lleva, sumando su value.

#### Atributos
Hereda todos los atributos de `PassiveEffects`. No tiene atributos propios.

#### Funciones

##### 🔹 `DefensivePassive(int id, string name, int value)`
**Descripción:**
El constructor no guarda nada propio de la clase hija, hereda las propiedades del padre.

##### 🔹 `int damageReceived(int damage) const override`
**Descripción:**
La función damageReceived() sobreescribe a la función de la clase hija, reduciendo el daño que recibe el dios junto al value de la pasiva, y devolviendo el resultado, asegurandose también de que el daño no baje de 0, siendo siempre el mínimo 0 de daño.

##### 🔹 `string getDescription() const override`
**Descripción:**
La función getDescription() conveirte el value de la pasiva en un string, para poder mostrarlo en el menu y enseñar cuanto ha aumentado la defensa con dicha herramienta

---

### InvisiblePassive
**Hereda de:** `PassiveEffects`

**Descripción:**
La clase hija InvisiblePassive es una clase que tiene el objetivo de poder saltar rondas, no es ni ofensiva ni defensiva, en base a una probabilidad, el dios se salta una ronda.

#### Atributos
Hereda todos los atributos de `PassiveEffects`. No tiene atributos propios.

#### Funciones

##### 🔹 `InvisiblePassive(int id, string name, int value)`
**Descripción:**
El constructor no guarda nada propio de la clase hija, hereda las propiedades del padre.

##### 🔹 `string getDescription() const override`
**Descripción:**
La función getDescription() convierte el value de la pasiva en un string, para poder mostrarlo en el menu, mostrando la probabilidad de saltarse una ronda.

##### 🔹 `bool skipsRound() const override`
**Descripción:**
La función skipsRound(), en base a random que genera una probabilidad, si el value es mayor que dicho random, devuelve que se puede saltarse de ronda, a lo contrario, no se puede saltar de ronda.

---

### Game
**Descripción:**
Se encarga de la simulación de combates jugador-NPC y NPC-NPC. Simula combates tipo piedra-papel-tijeras entre dos dioses, donde el ganador en cada turno ataca al perdedor, hasta que uno de los dos muere. Los empates se resuelven con un daño fijo a ambos dioses. 
Cada jugador elige una herramienta de su inventario antes de cada ciclo de piedra-papel-tijeras. Las elecciones de los NPCs se hacen de forma aleatoria.

#### Atributos
| Nombre | Tipo | Acceso | Descripción |
|--------|------|--------|-------------|
| `window` | `Window` | `public` | Ventana de la interfaz donde se muestra el juego. |

#### Funciones

##### 🔹 `Game()`
**Descripción:**
Constructor de la clase.

##### 🔹 `God* playRound(God* player, God* opponent)` (`public`)
**Descripción:**
Se encarga de simular un combate entre jugador y NPC, mostrando la interfaz y leyendo los inputs del jugador. Devuelve un puntero al dios ganador.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `player` | `God*` | Puntero al dios del jugador. |
| `opponent` | `God*` | Puntero al dios del oponente. |

##### 🔹 `God* simRound(God* god1, God* god2)` (`public`)
**Descripción:**
Simula un combate entre dos NPCs. Usa la misma lógica que playRound, pero sin mostrar la interfaz ni leer inputs. Devuelve un puntero al dios ganador.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `god1` | `God*` | Puntero al primer dios NPC. |
| `god2` | `God*` | Puntero al segundo dios NPC. |

##### 🔹 `int compareRPS(int choice1, int choice2)` (`private`)
**Descripción:**
Compara las elecciones de piedra-papel-tijeras de dos personajes y devuelve el resultado: 0 si empate, 1 si gana el primero, 2 si gana el segundo.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `choice1` | `int` | Elección del primer personaje. |
| `choice2` | `int` | Elección del segundo personaje. |

##### 🔹 `void resolveRPS(God* player1, God* player2, int resultRPS)` (`private`)
**Descripción:**
Resuelve el piedra-papel-tijeras según el resultado de compareRPS. Si hay un ganador, el ganador ataca al perdedor. Si hay empate, ambos jugadores reciben un daño fijo definido en el cabecero de `Game.cpp`.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `player1` | `God*` | Puntero al primer personaje. |
| `player2` | `God*` | Puntero al segundo personaje. |
| `resultRPS` | `int` | Resultado del piedra-papel-tijeras. |

##### 🔹 `string showAction(God* player, int action)` (`private`)
**Descripción:**
Genera un string con la acción que ha tomado un personaje en el piedra-papel-tijeras, para mostrarlo en la interfaz.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `player` | `God*` | Puntero al personaje. |
| `action` | `int` | Acción tomada por el personaje. (1, 2 o 3)|


##### 🔹 `void chooseTool(God* player, bool isPlayer)` (`private`)
**Descripción:**
Proceso de elección de una de las herramientas del inventario de un personaje. Si es el jugador, se muestra la interfaz y se leen inputs. Si es un NPC, se elige aleatoriamente.


**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `player` | `God*` | Puntero al personaje. |
| `isPlayer` | `bool` | Indica si el personaje es un jugador o un NPC. |

---

### Window
**Descripción:**
Se encarga de toda la interfaz del juego en la consola, dibujando las pantallas con arte ASCII y leyendo la opción que elige el jugador. No modifica nada del juego, solo recibe los datos, los muestra y devuelve la elección.
Cada pantalla se construye primero en memoria como una lista de filas de texto y después se imprime entera en la consola.

#### Estructuras

##### `GodName`
**Descripción:**
Enumeración con los diez dioses en el mismo orden que sus identificadores, empezando en 0. Se usa como posición para buscar su nombre y su arte.

##### `CombatState`
**Descripción:**
Es la estructura que recoge la información necesaria para dibujar el combate: el dios del jugador, el dios enemigo, la vida actual y la vida máxima de cada uno.

#### Atributos

| Nombre | Tipo | Acceso | Descripción |
|--------|------|--------|-------------|
| `width` | `int` | `private` | Número de columnas de la pantalla. |
| `height` | `int` | `private` | Número de filas de la pantalla. |
| `screen` | `vector<string>` | `private` | Contenido de la pantalla, con una cadena de texto por cada fila. |
| `lastState` | `CombatState` | `private` | Último combate dibujado, para mostrarlo de nuevo al elegir herramienta. |

#### Funciones

##### 🔹 `Window()` (`public`)
**Descripción:**
Constructor de la clase. Guarda el tamaño de la pantalla, ajusta el tamaño de la consola y deja la pantalla en blanco.

##### 🔹 `void clear()` (`private`)
**Descripción:**
Deja la pantalla en blanco, rellenando todas las filas con espacios.

##### 🔹 `void show()` (`private`)
**Descripción:**
Limpia la consola e imprime la pantalla fila a fila.

##### 🔹 `void put(int x, int y, const string& text)` (`private`)
**Descripción:**
Escribe un texto en la posición indicada de la pantalla. Lo que queda fuera de los límites no se escribe. El resto de funciones de dibujo se apoyan en esta.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `x` | `int` | Columna donde empieza el texto. |
| `y` | `int` | Fila donde se escribe. |
| `text` | `const string&` | Texto que se escribe. |

##### 🔹 `void putCentered(int y, const string& text)` (`private`)
**Descripción:**
Escribe un texto centrado en la fila indicada.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `y` | `int` | Fila donde se escribe. |
| `text` | `const string&` | Texto que se escribe. |

##### 🔹 `void drawBox(int x, int y, int w, int h)` (`private`)
**Descripción:**
Dibuja un recuadro, usado para el marco de la ventana, el cuadro de diálogo y las barras de vida.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `x` | `int` | Columna de la esquina superior izquierda. |
| `y` | `int` | Fila de la esquina superior izquierda. |
| `w` | `int` | Ancho del recuadro. |
| `h` | `int` | Alto del recuadro. |

##### 🔹 `void drawArt(int centerX, int baseY, const vector<string>& art)` (`private`)
**Descripción:**
Dibuja un arte ASCII centrado en una columna y apoyado en una fila. Los espacios no se dibujan, por lo que no tapan lo que hay detrás.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `centerX` | `int` | Columna donde queda el centro del dibujo. |
| `baseY` | `int` | Fila donde queda la parte de abajo del dibujo. |
| `art` | `const vector<string>&` | Filas de texto que forman el dibujo. |

##### 🔹 `void drawHealth(int x, int y, const string& name, int health, int maxHealth)` (`private`)
**Descripción:**
Dibuja el recuadro de vida de un dios, con su nombre, una barra proporcional a la vida que le queda y el valor numérico.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `x` | `int` | Columna del recuadro. |
| `y` | `int` | Fila del recuadro. |
| `name` | `const string&` | Nombre del dios. |
| `health` | `int` | Vida actual. |
| `maxHealth` | `int` | Vida máxima. |

##### 🔹 `void drawCombat(const CombatState& state, const string& text, const vector<string>& options)` (`private`)
**Descripción:**
Dibuja la escena del combate: el enemigo de frente arriba, el jugador de espaldas abajo, las dos barras de vida y el cuadro de diálogo. Si hay opciones, el cuadro se divide para mostrarlas numeradas.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `state` | `const CombatState&` | Datos del combate. |
| `text` | `const string&` | Texto del cuadro de diálogo. |
| `options` | `const vector<string>&` | Opciones que se muestran, puede estar vacía. |

##### 🔹 `void waitKey()` (`private`)
**Descripción:**
Espera a que el jugador pulse cualquier tecla.

##### 🔹 `int readOption(int total)` (`private`)
**Descripción:**
Pide un número entre 1 y el total de opciones, repitiendo la pregunta si no es válido. Devuelve la posición elegida, empezando en 0.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `total` | `int` | Número de opciones disponibles. |

##### 🔹 `int chooseWithPreview(const string& title, const string& hint, const vector<string>& names, const vector<string>& subtitles, const vector<vector<string>>& arts)` (`private`)
**Descripción:**
Muestra una lista y, al elegir un elemento, enseña su dibujo con la opción de confirmar o volver a la lista. Se usa para elegir el dios y la herramienta. Devuelve la posición elegida.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `title` | `const string&` | Título de la pantalla. |
| `hint` | `const string&` | Indicación que se muestra abajo. |
| `names` | `const vector<string>&` | Nombres de los elementos. |
| `subtitles` | `const vector<string>&` | Subtítulo de cada elemento. |
| `arts` | `const vector<vector<string>>&` | Dibujo de cada elemento. |

##### 🔹 `void showTitle()` (`public`)
**Descripción:**
Muestra la portada del juego hasta que se pulsa una tecla.

##### 🔹 `void showMessage(const string& text)` (`public`)
**Descripción:**
Muestra un mensaje en el centro de la pantalla y espera una tecla.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `text` | `const string&` | Mensaje que se muestra. |

##### 🔹 `int chooseFromList(const string& title, const string& hint, const vector<string>& options)` (`public`)
**Descripción:**
Muestra una lista numerada y devuelve la posición elegida. Si la lista está vacía devuelve -1.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `title` | `const string&` | Título de la pantalla. |
| `hint` | `const string&` | Indicación que se muestra abajo. |
| `options` | `const vector<string>&` | Opciones de la lista. |

##### 🔹 `int chooseGod(int total = NUM_GODS)` (`public`)
**Descripción:**
Muestra los primeros dioses hasta el total indicado, con vista previa de cada uno. Devuelve la posición del dios elegido.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `total` | `int` | Número de dioses que se pueden elegir. |

##### 🔹 `int chooseTool(const vector<string>& names, const vector<string>& descriptions)` (`public`)
**Descripción:**
Pantalla para elegir la herramienta inicial, con vista previa y la descripción de su pasiva. Admite hasta tres herramientas. Devuelve la posición elegida, o -1 si la lista no es válida.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `names` | `const vector<string>&` | Nombres de las herramientas. |
| `descriptions` | `const vector<string>&` | Descripción de la pasiva de cada herramienta. |

##### 🔹 `int chooseCombatTool(const vector<string>& names, const vector<string>& descriptions)` (`public`)
**Descripción:**
Muestra en el cuadro de diálogo del combate las herramientas del inventario con su pasiva. Devuelve la posición elegida, o -1 si la lista está vacía.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `names` | `const vector<string>&` | Nombres de las herramientas. |
| `descriptions` | `const vector<string>&` | Descripción de la pasiva de cada herramienta. |

##### 🔹 `void showCombat(const CombatState& state, const string& text)` (`public`)
**Descripción:**
Muestra el combate con un texto y espera una tecla.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `state` | `const CombatState&` | Datos del combate. |
| `text` | `const string&` | Texto del cuadro de diálogo. |

##### 🔹 `int chooseAction(const CombatState& state, const string& text, const vector<string>& options)` (`public`)
**Descripción:**
Muestra el combate con las opciones numeradas, hasta un máximo de seis. Devuelve la posición elegida, o -1 si no hay opciones.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `state` | `const CombatState&` | Datos del combate. |
| `text` | `const string&` | Texto del cuadro de diálogo. |
| `options` | `const vector<string>&` | Opciones disponibles. |

---

## Library (estructuras de datos y funciones auxiliares)
**Descripción:**
Clase auxiliar con funciones que se usan en el main para ordenar el código, facilitar el acceso a las otras clases si las quieres usar y evitar las dependencias circulares.

### Estructuras

#### `GodData`
**Descripción:**
Es la estructura que recoge toda la información necesaria para la creación un dios. Para evitar dependencias circulares se ha puesto el id de la herramienta, en vez de la referencia del objeto.

#### `ToolData`
**Descripción:**
Es la estructura que recoge toda la información necesaria para la creación de una herramienta. Para evitar dependencias circulares se ha puesto el id del efecto pasivo que altera la herramienta, en vez de la referencia del objeto.

### Funciones

##### 🔹 `God* FindGodById(int id, vector<God>& gods)`
**Descripción:**
Dado un identificador y una lista, recorre dicha lista en busca de el elemento que su propio identificador coincida con el valor pasado por parámetro y devuelve ese elemento de la lista.

##### 🔹 `God* FindGodById(int id, vector<God*>& gods)`
**Descripción:**
Es la misma función que la anterior pero con sobrecarga para poder usarla con lista de objectos y con lista de referencias a objetos.

##### 🔹 `void EraseGodOfList(int id, vector<God*>& gods)`
**Descripción:**
Dado un identificador y una lista de dioses, la función busca el dios con el mismo identificador que la variable pasada por parámetro y elimina el dios de la lista.

##### 🔹 `Tool* FindToolById(int id, vector<Tool*>& tools)`
**Descripción:**
Dado un identificador y una lista de herramientas cualquiera, recorre la lista en busca de un elemento que su identificador coincida con la variable pasada por parámetro.

##### 🔹 `Tool* FindToolById(int id, vector<Tool>& tools)`
**Descripción:**
Es la misma función que la anterior pero con sobrecarga para poder usarla con lista de objectos y con lista de referencias a objetos.

##### 🔹 `bool IsGodInList(God* god, vector<God*>& gods)`
**Descripción:**
Dada la referencia de un dios y una lista de dioses, recorre la lista en busca del dios, si encuentra el dios devuelve true.

##### 🔹 `void UpdateGodLists(God* winner, God* loser, vector<God*>& restGods, vector<God*>& winnerGods, vector<God*>& loserGods)`
**Descripción:**
Se trata de una función que comprueba el estado de todos los dioses, organizándolos en listas de victorias y derrotas. También hay una lista que se pasa por parámetros y hace referencia a la lista de dioses que quedan vivos, el conjunto de ambas listas.

Si el dios ganador no estaba en ninguna lista, porque no había participado en ninguna batalla, se añade a la lista de los victoriosos; si estaba en la lista de los victoriosos, al igual que en la de derrotados, se mantiene en esa lista.

Si el dios perdedor no estaba en ninguna lista o estaba en la lista de los victoriosos, se mueve a la lista de los perdedores, eliminándolo de la lista de las victorias; si estaba en la lista de los derrotados, se elimina de la lista y del juego.

---

## Programa principal
**Descripción:**
Se trata del código central del juego, dónde se hace la interacción con el usuario. Haciéndole elegir el número de personajes, su personaje y su herramienta. 

Se presenta el bucle de juego, donde se iteran las rondas hasta que el jugador gane o muera. Se divide en dos grandes partes, la simulación de las batallas del usuario contra un NPC elegido de forma aleatoria y las batallas de los NPCs entre ellos por parejas de forma automática.

Cada dios tiene dos vidas: la primera derrota lo pasa a la lista de derrotados, y la segunda lo elimina del juego. Si el usuario gana un combate, consigue herramientas nuevas.

### Funciones

##### 🔹 `vector<God> CreateListGods(const vector<GodData>& godsData, const vector<Tool>& tools, int numPlayers)`
**Descripción:**
Crea los dioses que participan en la partida a partir de sus datos base creados anteriormente al inicio del juego (godsData). Solo coge los numPlayers primeros, y a cada uno le asigna la herramienta cuyo id coincide con su toolId. Devuelve un vector<God>.

##### 🔹 `vector<Tool> CreateListTools(const vector<ToolData>& toolsData, const vector<PassiveEffects*> passiveEffectsData)`
**Descripción:**
Crea las herramientas a partir de sus datos (toolData). A cada una le asocia el efecto pasivo cuyo id coincide con su passiveId. Devuelve un vector<Tool>.

##### 🔹 `void SimulateRoundNPC(Game& game, vector<God*>& restGodsNPCs, vector<God*>& restGods, vector<God*>& winnerGods, vector<God*>& loserGods)`
**Descripción:**
Simula de forma automática los combates entre los dioses no controlados por el usuario. Los empareja de dos en dos según su orden en la lista, resuelve cada combate con game.simRound y actualiza las listas con UpdateGodLists. Si el número de NPCs es impar, el último no combate esa ronda. La función devuelve el dios ganador.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `game` | `Game&` | La referencia de la clase Game |
| `restGodsNPCs` | `vector<God*>&` | Lista de los dioses vivos excepto el del usuario. |
| `restGods` | `vector<God*>&` | Lista de todos los dioses vivos. Se modifica: se eliminan los perdedores. |
| `winnerGods` | `vector<God*>&` | Lista de los dioses que han ganado algún combate. |
| `loserGods` | `vector<God*>&` | Lista de los dioses perdedores. |

##### 🔹 `God* SimulateRoundUser(Game& game, God* userGod, vector<God*>& restGods, vector<God*>& winnerGods, vector<God*>& loserGods)`
**Descripción:**
Gestiona el combate del usuario. Elige un rival aleatorio entre los dioses vivos, juega el combate con game.playRound y, si el usuario gana, le da herramientas que todavía no tenía. Después actualiza las listas con UpdateGodLists y devuelve el ganador. La función devuelve el dios ganador.

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `game` | `Game&` | La referencia de la clase Game. |
| `userGod` | `God*` | Dios del usuario. |
| `restGods` | `vector<God*>&` | Lista de todos los dioses vivos, de la que se elige el rival. |
| `winnerGods` | `vector<God*>&` |Lista de los dioses que han ganado algún combate. |
| `loserGods` | `vector<God*>&` | Listo de los dioses perdedores. |
| `ListOfTools` | `const vector<Tool>&` | Lista de todas las herramientas del juego, de la que el usuario recibe las nuevas al ganar. |

##### 🔹 `int main()`
**Descripción:**
Prepara la partida y ejecuta el bucle principal.
