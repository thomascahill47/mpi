CSCI 473 - Assignment 5: MPI Global Sum
========================================

DESCRIPTION
-----------
This project implements two MPI global sum functions using only point-to-point
communication (MPI_Ssend and MPI_Recv). No collective routines are used.

  global_sumA: Simple SPMD reduction.
    - All non-zero ranks send their value to rank 0.
    - Rank 0 accumulates the total, then sends the result back to everyone.
    - O(N) messages, easy to understand.

  global_sumB: Butterfly (all-to-all) tree-based reduction.
    - Uses log2(N) phases. In each phase, every process exchanges its
      partial sum with a partner determined by XOR-ing rank with the phase stride.
    - After log2(N) phases, ALL processes hold the global sum.
    - O(log N) phases — more scalable than version A.

FILES
-----
  code/gsum.c       Main driver. Each process's my_value = its rank.
                    Calls both global_sumA and global_sumB, prints results.
  code/functions.c  Implementations of global_sumA and global_sumB.
  code/functions.h  Function prototypes.
  code/Makefile     Build instructions.
  code/sbatch.bash  SLURM batch script for running on Expanse.
  presentation/     PowerPoint with voice narration.
  data/             Sample timing data from experiments.
  README.txt        This file.

HOW TO COMPILE
--------------
  cd code
  make

HOW TO RUN LOCALLY (if MPI is installed)
------------------------------------------
  mpirun -n 4 ./driver

HOW TO RUN ON EXPANSE
-----------------------
  1. Edit sbatch.bash and replace YOUR_ACCOUNT with your allocation.
  2. Submit:
       sbatch sbatch.bash
  3. Check output in gsum_out_<jobid>.txt

REQUIREMENTS
------------
  - Number of processes MUST be a power of 2 (2, 4, 8, 16, ...).
    The program will print an error and exit if this is not satisfied.

EXPECTED OUTPUT (example with 4 processes)
-------------------------------------------
  [global_sumA] Process 0 has Sum = 6.000000
  [global_sumA] Process 1 has Sum = 6.000000
  [global_sumA] Process 2 has Sum = 6.000000
  [global_sumA] Process 3 has Sum = 6.000000
  [global_sumA] Time: 0.000123 seconds  (size=4)
  [global_sumB] Process 0 has Sum = 6.000000
  ...
  [global_sumB] Time: 0.000045 seconds  (size=4)

  (Sum = 0+1+2+3 = 6)
