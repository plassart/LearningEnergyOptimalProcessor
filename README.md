# LearningEnergyOptimalProcessor

## Project Structure

The project is organized into two main directories:

```text
finite_case/
│
├── data_taches/       # Input files describing the task architecture
│
├── finite_case/       # Project source code and Makefile
```

### Directory Description

| Directory | Description |
|---|---|
| `data_taches/` | Contains input files describing the task architecture. |
| `finite_case/` | Contains the project source code and the Makefile |

## Build and Run

From the project root directory (`finite_case/`), simply run:

```bash
make run
```

This command automatically compiles the program (if necessary) and executes it using the input file configured in the `Makefile`.

## Output

The results are displayed directly in the terminal with the following format :  

```bash
cost_OA 29.0517  Online 24.4888 Optimal 24.4888 Qlearning 33.6526
```

Each number represents the energy cost obtained with the corresponding policy.