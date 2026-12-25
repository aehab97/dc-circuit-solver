# DC Circuit Solver (Circuits 101) 

A lightweight C++ command-line tool that solves linear DC circuits using **Modified Nodal Analysis (MNA)** and **Gaussian Elimination with Partial Pivoting**—built completely from scratch using only basic arrays, loops, and functions (no external math libraries, no `struct`, `class`, or `vector`).

## Features
- **Automated Equation Formulation:** Builds the augmented system matrix $[A \mid b]$ directly from element stamps.
- **Supported Elements:**
  - Independent Resistors (`R`)
  - Independent Voltage Sources (`V`) — including supernodes
  - Independent Current Sources (`I`)
- **Numerical Stability:** Uses **Gaussian elimination with partial pivoting** and checks for singular/unsolvable circuits (floating nodes, short circuits, conflicting sources).
- **Input Validation:** Ignores unknown element types, out-of-range node numbers, and zero-value resistors.
- **AI-Ready Workflow:** Includes a ready-to-use prompt (`docs/guide.md`) that converts any circuit diagram image into the exact plain-text netlist format.


## How It Works

### Program Structure (6 Functions)
1. `readCircuit()` — Reads the number of non-ground nodes and circuit elements into parallel arrays (`type`, `nodeA`, `nodeB`, `value`).
2. `buildMatrix()` — Initializes the augmented matrix `M` and adds each element's MNA stamp.
3. `printMatrix()` — Prints the linear system `[A | b]`.
4. `solve()` — Solves `[A | b]` via Gaussian elimination with partial pivoting and back substitution.
5. `printResults()` — Displays all node voltages and voltage source currents (into the `+` terminal).
6. `main()` — Runs the pipeline in sequence.

### Input Format
- First line: number of non-ground nodes (`N`). Ground is always node `0`.
- Each following line: `TYPE a b value` (in base SI units: Ohms, Volts, Amps).
  - `R a b value` — Resistor between nodes `a` and `b` (`value > 0`)
  - `V a b value` — Voltage source where `V(a) - V(b) = value` (`a` is `+`, `b` is `-`)
  - `I a b value` — Current source flowing from `a` to `b` through the source
- Last line: `end`

> [!IMPORTANT]
> **Read the guide first!** Before running the solver, please check [`docs/guide.md`](docs/guide.md) (or the **Netlist Input Format** & **AI Prompt** sections below) to make sure your node numbering, polarities, and SI units match the expected format.