#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <mpi.h>

/* Global sum using simple SPMD reduction:
 * All processes send to rank 0, rank 0 sums, then broadcasts result */
void global_sumA(double* result, int rank, int size, double my_value);

/* Global sum using butterfly (all-to-all) tree-based reduction:
 * log2(size) phases, every process ends up with the global sum */
void global_sumB(double* result, int rank, int size, double my_value);

#endif /* FUNCTIONS_H */
