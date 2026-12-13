# CONWAY'S GAME OF LIFE
![Simulation Gif](vid.gif)
## Background

A re-implementation of the popular Cellular automata simulation "Conway's game of life" in **C** programming language. The Game of life was invented by English mathematician **John Horton Conway** (1937–2020) in 1970. The project uses the terminal as the canvas to render the grid on and during the runtime of the program manages a 2D array to represent the grid in the memory. The current version of the game is tested with the **Glider**.

## Things Learned

- Using C escape sequences to control output (moving cursor, clearing the terminal, etc.).
- Using Multi-Dimensional Arrays to represent objects like 2D grids.
- Reimplementing algorithms based on descriptions. 
- Moore Neighbourhood.

### COMPILING
**Linux**
```
    git clone https://github.com/SameerAhmedCdev/Conway-game-of-life-in-C.git
    cd Conway-game-of-life-in-C
    make
    ./conway
```
**Windows**
```
    git clone https://github.com/SameerAhmedCdev/Conway-game-of-life-in-C.git
    cd Conway-game-of-life-in-C
    make
    ./conway
```

## TODO
1. Support user input, as of now anything simulated must be hard coded in the source code.
2. Upgrade the limited canvas of the terminal, colors etc.