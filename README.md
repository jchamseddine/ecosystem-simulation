# Ecosystem Simulation in C

> University project implementing a prey-predator ecosystem simulation with dynamic population management

## Overview

This project implements a **virtual ecosystem simulation** where prey and predators evolve in a toroidal world of 20×50 cells. The simulation models species interactions, reproduction, resource consumption (grass), and population dynamics.

### Learning Objectives

- Master **linked lists** in C
- Advanced **dynamic memory management** (malloc/free)
- Complex **data structures**
- Data **persistence** (file I/O)
- **Multi-file project** organization
- **Makefile** usage for compilation
- Debugging with **valgrind** and **assertions**

---

## Quick Start

### Prerequisites

```bash
gcc (version 9.0+)
make
valgrind (optional, for memory checking)
gnuplot (optional, for graph visualization)
```

### Installation

```bash
# Clone the repository
git clone https://github.com/your-username/ecosystem-simulation.git
cd ecosystem-simulation

# Compile the project
make all

# Run the simulation
./ecosys
```

### Building Different Modules

```bash
make tests_ecosys    # Main unit tests
make tests_ecosys2   # Persistence tests
make ecosys          # Complete simulation
make clean           # Clean compiled files
```

---

## Project Structure

```
.
├── ecosys.h                    # Structures and prototypes
├── ecosys.c                    # Function implementations
├── main_ecosys.c               # Main simulation program
├── main_tests.c                # Unit tests
├── main_tests2.c               # Persistence tests
├── Makefile.txt                # Compilation script
├── ecosysteme_ecriture.txt     # State save file
├── Evol_Pop.txt                # Evolution data
└── README.md                   # This file
```

---

## Usage

### Running a Simulation

```bash
./ecosys
```

The simulation:
- Creates 100 initial prey and 70 predators
- Runs for a maximum of 200 iterations
- Generates the `Evol_Pop.txt` file with statistics
- Stops if one population becomes extinct

### Visualizing the Ecosystem

The program displays the ecosystem state in ASCII format:

```
+--------------------------------------------------+
| *        O                                       |
|* *O * **O          @                             |
| O*O              O                               |
|OO         O   O                                  |
| @ O O                                            |
+--------------------------------------------------+
Nb proies :    17    Nb predateurs :    17
```

**Legend:**
- `*` : Prey
- `O` : Predator
- `@` : Prey and predator on the same cell
- ` ` : Empty cell

### Visualizing Graphs

```bash
gnuplot
> plot "Evol_Pop.txt" using 1:2 with lines title "prey"
> replot "Evol_Pop.txt" using 1:3 with lines title "predators"
```

---

## Simulation Model

### Animal Structure

```c
typedef struct _animal {
    int x, y;              // Position (0-19, 0-49)
    int dir[2];            // Direction (-1, 0, 1)
    float energie;         // Energy level
    struct _animal *suivant; // Next animal pointer
} Animal;
```

### Simulation Parameters

| Parameter | Value | Description |
|-----------|-------|-------------|
| `SIZE_X` | 20 | World width |
| `SIZE_Y` | 50 | World height |
| `p_ch_dir` | 0.01 | Probability of direction change |
| `p_reproduce_proie` | 0.4 | Prey reproduction probability |
| `p_reproduce_predateur` | 0.5 | Predator reproduction probability |
| `temps_repousse_herbe` | -15 | Grass regrowth time |

### Simulation Rules

**Each iteration:**

1. **Prey:**
   - Move according to their direction
   - Lose 1 energy point
   - Eat grass if available
   - Reproduce (0.4 probability)
   - Die if energy ≤ 0

2. **Predators:**
   - Move according to their direction
   - Lose 1 energy point
   - Eat prey on their cell
   - Reproduce (0.5 probability)
   - Die if energy ≤ 0

3. **Grass:**
   - Regrows progressively (+1 per iteration)
   - Becomes available again after 15 iterations

---

## Features

### Linked List Management

- `creer_animal()` : Create an animal
- `ajouter_en_tete_animal()` : Insert at head
- `ajouter_animal()` : Add with validation
- `enlever_animal()` : Remove an animal
- `liberer_liste_animaux()` : Free memory
- `compte_animal_rec()` / `compte_animal_it()` : Count animals

### Display and Visualization

- `afficher_ecosys()` : ASCII rendering of the world
- `clear_screen()` : Clear screen (ANSI codes)

### Data Persistence

- `ecrire_ecosys()` : Save to file
- `lire_ecosys()` : Load from file

File format:
```
<proies>
x=17 y=27 dir=[-1 -1] e=80.273750
...
</proies>
<predateurs>
x=8 y=41 dir=[-1 0] e=61.052620
...
</predateurs>
```

### Simulation Mechanics

- `bouger_animaux()` : Movement with toroidal wrapping
- `reproduce()` : Reproduction with energy division
- `animal_en_XY()` : Collision detection
- `rafraichir_proies()` : Update prey
- `rafraichir_predateurs()` : Update predators
- `rafraichir_monde()` : Grass growth

---

## Simulation Results

### Population Dynamics Example

```
Iteration    Prey    Predators
    0        100         70
    5        312        489
   10        177       1093
   15         15        951
   20         17        232
   25         39         28
   30        133          7
   32        209          0
```

### Observations

1. **Growth phase** (0-6): Both populations increase
2. **Predator peak** (7-10): Predator overpopulation, prey decline
3. **Collapse** (11-31): Lack of prey, gradual predator extinction
4. **Prey recovery** (32+): Prey multiply in the absence of predators

This dynamic illustrates the **Lotka-Volterra model** of prey-predator systems.

---

## Testing

### Toroidal World Validation

```bash
./tests_ecosys
```

Verifies that animals at world boundaries reappear on the opposite side.

### Reproduction Test

With `p_reproduce_proie = 1.0`, the population doubles at each iteration.

### Memory Testing

```bash
valgrind --leak-check=full ./ecosys
```

No memory leaks detected.

---

## Code Examples

### Create an Animal and Add to List

```c
Animal *liste_proies = NULL;
ajouter_animal(10, 25, 50.0, &liste_proies);
```

### Save the Ecosystem

```c
ecrire_ecosys("ecosysteme.txt", liste_predateurs, liste_proies);
```

### Load the Ecosystem

```c
Animal *proies = NULL;
Animal *predateurs = NULL;
lire_ecosys("ecosysteme.txt", &predateurs, &proies);
```

### Simulate One Iteration

```c
int monde[SIZE_X][SIZE_Y] = {0};

rafraichir_proies(&liste_proies, monde);
rafraichir_predateurs(&liste_predateurs, &liste_proies);
afficher_ecosys(liste_proies, liste_predateurs);
```

---

## Debugging

### Active Assertions

The code extensively uses `assert()` to validate:
- Valid coordinates: `0 ≤ x < SIZE_X`, `0 ≤ y < SIZE_Y`
- Correct directions: `-1 ≤ dir[i] ≤ 1`
- Non-NULL pointers

### Disable Assertions (Production Mode)

```bash
gcc -DNDEBUG -O2 -o ecosys ecosys.c main_ecosys.c -lm
```

### Memory Verification

```bash
valgrind --leak-check=full --show-leak-kinds=all ./ecosys
```

**Expected result:**
```
==XXXXX== LEAK SUMMARY:
==XXXXX==    definitely lost: 0 bytes in 0 blocks
==XXXXX==    indirectly lost: 0 bytes in 0 blocks
```

---

## Future Improvements

- Graphical interface (SDL/ncurses)
- Configurable parameters via .ini file
- Multiple species of prey/predators
- Obstacles and refuge zones
- Genetics and trait evolution
- Parallelization (OpenMP/threads)
- CSV export for statistical analysis
- 3D evolution visualization

---

## Author

**Jad Chamseddine**
Student - Sorbonne University
Module LU2IN018 - C Programming

---

## Resources

- [GNU C Reference Manual](https://www.gnu.org/software/gnu-c-manual/)
- [Valgrind Documentation](https://valgrind.org/docs/manual/)
- [GDB Debugging Tutorial](https://www.gnu.org/software/gdb/documentation/)
- [Lotka-Volterra Model](https://en.wikipedia.org/wiki/Lotka%E2%80%93Volterra_equations)

---

<div align="center">
Made with C at Sorbonne University
</div>
