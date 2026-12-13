# Gods-Battle-Royale
Proyecto de juego battle royale en C++ para la consola de Windows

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

### Idea principal
<!-- Explicar la idea principal del proyecto. -->

### Reglas del juego
<!-- Explicar cómo funcionan una partida y una ronda. -->

### Sistema de combate
<!-- Explicar cómo interactúan el ataque, la defensa, las herramientas y las pasivas. -->

---

## Cómo compilar y ejecutar
<!-- Requisitos, cómo abrir la solución y cómo ejecutar el juego. -->

---

## Estructura del proyecto

| Archivo | Contenido |
|------|----------|
| `God.h` / `God.cpp` | |
| `Tool.h` / `Tool.cpp` | |
| `PassiveEffects.h` / `PassiveEffects.cpp` | |
| `AttackPassive.h` / `AttackPassive.cpp` | |
| `DefensivePassive.h` / `DefensivePassive.cpp` | |
| `InvisiblePassive.h` / `InvisiblePassive.cpp` | |
| `Game.h` / `Game.cpp` | |
| `Library.h` / `Library.cpp` | |
| `Gods_BattleRoyale.cpp` | |

---

## Documentación de clases

---

### God
**Descripción:**
<!-- Qué representa esta clase. -->

#### Atributos

| Nombre | Tipo | Acceso | Descripción |
|--------|------|--------|-------------|
| `id` | `int` | `private` | |
| `health` | `int` | `private` | |
| `initialhealth` | `int` | `private` | |
| `damage` | `int` | `private` | |
| `defense` | `int` | `private` | |
| `attackMultiplier` | `float` | `private` | |
| `defenseMultiplier` | `float` | `private` | |
| `healthMultiplier` | `float` | `private` | |
| `name` | `string` | `protected` | |
| `tool` | `Tool` | `protected` | |
| `tools` | `vector<Tool>` | `protected` | |

#### Funciones

##### 🔹 `God(string name, int id, int damage, int defense, int health, float attackMultiplier, float defenseMultiplier, float healthMultiplier, Tool tool)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `name` | `string` | |
| `id` | `int` | |
| `damage` | `int` | |
| `defense` | `int` | |
| `health` | `int` | |
| `attackMultiplier` | `float` | |
| `defenseMultiplier` | `float` | |
| `healthMultiplier` | `float` | |
| `tool` | `Tool` | |

**Salida:** Constructor.

##### 🔹 `void receiveDamage(int damagereceived)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `damagereceived` | `int` | |

**Salida:** `void`

##### 🔹 `bool isAlive() const`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `bool`

##### 🔹 `void attack(God& objective)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `objective` | `God&` | |

**Salida:** `void`

##### 🔹 `void setTool(const Tool& tool)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `tool` | `const Tool&` | |

**Salida:** `void`

##### 🔹 `void pickUpTool(const Tool& tool)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `tool` | `const Tool&` |  |

**Salida:** `void`

##### 🔹 `void swapTool(int numTool)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `numTool` | `int` | |

**Salida:** `void`

##### 🔹 `void showInfo() const`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `void`

##### 🔹 `void resetStats()`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `void`

##### 🔹 `int getId()`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `int`

##### 🔹 `string getName()`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `string`

##### 🔹 `int getHealth()`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `int`

##### 🔹 `int getNumberOfTools()`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `int`

##### 🔹 `vector<string> getToolNames()`
**Descripción:**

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

**Entradas:** Ninguna.

**Salida:** `int`

---

### PassiveEffects
**Descripción:**
<!-- Qué representa esta clase base abstracta y cómo la usan sus subclases. -->

#### Atributos

| Nombre | Tipo | Acceso | Descripción |
|--------|------|--------|-------------|
| `id` | `int` | `private` | |
| `name` | `string` | `protected` | |
| `value` | `int` | `protected` | |

#### Funciones

##### 🔹 `PassiveEffects(int id, string name, int value)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `id` | `int` | |
| `name` | `string` | |
| `value` | `int` | |

**Salida:** Constructor.

##### 🔹 `virtual ~PassiveEffects()`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** Destructor.

##### 🔹 `virtual int damageDealt(int damage) const`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `damage` | `int` | |

**Salida:** `int`

##### 🔹 `virtual int damageReceived(int damage) const`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `damage` | `int` | |

**Salida:** `int`

##### 🔹 `virtual string getDescription() const = 0`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `string`

##### 🔹 `virtual bool skipsRound() const`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `bool`

##### 🔹 `int getId() const`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `int`

---

### AttackPassive
**Hereda de:** `PassiveEffects`

**Descripción:**
<!-- Qué hace esta pasiva. -->

#### Atributos
Hereda todos los atributos de `PassiveEffects`. No tiene atributos propios.

#### Funciones

##### 🔹 `AttackPassive(int id, string name, int value)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `id` | `int` | |
| `name` | `string` | |
| `value` | `int` | |

**Salida:** Constructor.

##### 🔹 `int damageDealt(int damage) const override`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `damage` | `int` | |

**Salida:** `int`

##### 🔹 `string getDescription() const override`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `string`

---

### DefensivePassive
**Hereda de:** `PassiveEffects`

**Descripción:**
<!-- Qué hace esta pasiva. -->

#### Atributos
Hereda todos los atributos de `PassiveEffects`. No tiene atributos propios.

#### Funciones

##### 🔹 `DefensivePassive(int id, string name, int value)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `id` | `int` | |
| `name` | `string` | |
| `value` | `int` | |

**Salida:** Constructor.

##### 🔹 `int damageReceived(int damage) const override`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `damage` | `int` | |

**Salida:** `int`

##### 🔹 `string getDescription() const override`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `string`

---

### InvisiblePassive
**Hereda de:** `PassiveEffects`

**Descripción:**
<!-- Qué hace esta pasiva. -->

#### Atributos
Hereda todos los atributos de `PassiveEffects`. No tiene atributos propios.

#### Funciones

##### 🔹 `InvisiblePassive(int id, string name, int value)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `id` | `int` | |
| `name` | `string` | |
| `value` | `int` | |

**Salida:** Constructor.

##### 🔹 `string getDescription() const override`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `string`

##### 🔹 `bool skipsRound() const override`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `bool`

---

### Game
**Descripción:**
<!-- De qué se encarga esta clase. -->

#### Atributos
Sin atributos.

#### Funciones

##### 🔹 `Game()`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** Constructor.

##### 🔹 `God* playRound(God* player, God* opponent)` (`public`)
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `player` | `God*` | |
| `opponent` | `God*` | |

**Salida:** `God*`

##### 🔹 `God* simRound(God* god1, God* god2)` (`public`)
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `god1` | `God*` | |
| `god2` | `God*` | |

**Salida:** `God*`

##### 🔹 `int compareRPS(int choice1, int choice2)` (`private`)
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `choice1` | `int` | |
| `choice2` | `int` | |

**Salida:** `int`

##### 🔹 `void resolveRPS(God* player1, God* player2, int resultRPS)` (`private`)
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `player1` | `God*` | |
| `player2` | `God*` | |
| `resultRPS` | `int` | |

**Salida:** `void`

##### 🔹 `void showAction(God* player, int action)` (`private`)
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `player` | `God*` | |
| `action` | `int` | |

**Salida:** `void`

##### 🔹 `void chooseTool(God* player, bool isPlayer)` (`private`)
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `player` | `God*` | |
| `isPlayer` | `bool` | |

**Salida:** `void`

---

## Library (estructuras de datos y funciones auxiliares)
**Descripción:**
<!-- Qué contiene este módulo. -->

### Estructuras

#### `GodData`
**Descripción:**

| Nombre | Tipo | Descripción |
|------|------|-------------|
| `id` | `int` | |
| `name` | `string` | |
| `attack` | `int` | |
| `defense` | `int` | |
| `health` | `int` | |
| `attackMultiplier` | `float` | |
| `defenseMultiplier` | `float` | |
| `healthMultiplier` | `float` | |
| `toolId` | `int` | |

#### `ToolData`
**Descripción:**

| Nombre | Tipo | Descripción |
|------|------|-------------|
| `id` | `int` | |
| `name` | `string` | |
| `passiveId` | `int` | |
| `plusDefense` | `int` | |
| `plusAttack` | `int` | |

### Funciones

##### 🔹 `God* FindGodById(int id, vector<God>& gods)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `id` | `int` | |
| `gods` | `vector<God>&` | |

**Salida:** `God*`

##### 🔹 `God* FindGodById(int id, vector<God*>& gods)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `id` | `int` | |
| `gods` | `vector<God*>&` | |

**Salida:** `God*`

##### 🔹 `void EraseGodOfList(int id, vector<God*>& gods)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `id` | `int` | |
| `gods` | `vector<God*>&` | |

**Salida:** `void`

##### 🔹 `Tool* FindToolById(int id, vector<Tool*>& tools)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `id` | `int` | |
| `tools` | `vector<Tool*>&` | |

**Salida:** `Tool*`

##### 🔹 `Tool* FindToolById(int id, vector<Tool>& tools)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `id` | `int` | |
| `tools` | `vector<Tool>&` | |

**Salida:** `Tool*`

##### 🔹 `bool IsGodInList(God* god, vector<God*>& gods)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `god` | `God*` | |
| `gods` | `vector<God*>&` | |

**Salida:** `bool`

##### 🔹 `void UpdateGodLists(God* winner, God* loser, vector<God*>& restGods, vector<God*>& winnerGods, vector<God*>& loserGods)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `winner` | `God*` | |
| `loser` | `God*` | |
| `restGods` | `vector<God*>&` | |
| `winnerGods` | `vector<God*>&` | |
| `loserGods` | `vector<God*>&` | |

**Salida:** `void`

---

## Programa principal
**Descripción:**
<!-- Explicar el flujo del programa de principio a fin. -->

### Funciones

##### 🔹 `vector<God> CreateListGods(const vector<GodData>& godsData, const vector<Tool>& tools, int numPlayers)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `godsData` | `const vector<GodData>&` | |
| `tools` | `const vector<Tool>&` | |
| `numPlayers` | `int` | |

**Salida:** `vector<God>`

##### 🔹 `vector<Tool> CreateListTools(const vector<ToolData>& toolsData, const vector<PassiveEffects*> passiveEffectsData)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `toolsData` | `const vector<ToolData>&` | |
| `passiveEffectsData` | `const vector<PassiveEffects*>` | |

**Salida:** `vector<Tool>`

##### 🔹 `void SimulateRoundNPC(Game& game, vector<God*>& restGodsNPCs, vector<God*>& restGods, vector<God*>& winnerGods, vector<God*>& loserGods)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `game` | `Game&` | |
| `restGodsNPCs` | `vector<God*>&` | |
| `restGods` | `vector<God*>&` | |
| `winnerGods` | `vector<God*>&` | |
| `loserGods` | `vector<God*>&` | |

**Salida:** `void`

##### 🔹 `God* SimulateRoundUser(Game& game, God* userGod, vector<God*>& restGods, vector<God*>& winnerGods, vector<God*>& loserGods)`
**Descripción:**

**Entradas:**

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `game` | `Game&` | |
| `userGod` | `God*` | |
| `restGods` | `vector<God*>&` | |
| `winnerGods` | `vector<God*>&` | |
| `loserGods` | `vector<God*>&` | |

**Salida:** `God*`

##### 🔹 `int main()`
**Descripción:**

**Entradas:** Ninguna.

**Salida:** `int`
