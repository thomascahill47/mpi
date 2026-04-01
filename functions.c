#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include "functions.h"

/*
 * global_sumA: Simple SPMD reduction
 *
 * Strategy:
 *   1. Every non-zero rank sends its value to rank 0.
 *   2. Rank 0 receives each value one at a time and accumulates the sum.
 *   3. Rank 0 sends the final sum back to every other rank.
 *
 * Communication count: 2*(size-1) messages total — straightforward and easy to follow.
 */
void global_sumA(double* result, int rank, int size, double my_value)
{
    double start, end;
    double received;
    int i;
    MPI_Status status;

    start = MPI_Wtime();

    *result = my_value; /* each process starts with its own value */

    if (rank == 0) {
        /* Step 1: Rank 0 receives from every other rank, one at a time */
        for (i = 1; i < size; i++) {
            MPI_Recv(&received, 1, MPI_DOUBLE, i, 0, MPI_COMM_WORLD, &status);
            *result += received;
        }

        /* Step 2: Rank 0 sends the global sum back to every other rank */
        for (i = 1; i < size; i++) {
            MPI_Ssend(result, 1, MPI_DOUBLE, i, 0, MPI_COMM_WORLD);
        }
    } else {
        /* Non-zero ranks: send my_value to rank 0, then wait for the answer */
        MPI_Ssend(&my_value, 1, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
        MPI_Recv(result, 1, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD, &status);
    }

    end = MPI_Wtime();

    if (rank == 0) {
        printf("[global_sumA] Time: %.6f seconds  (size=%d)\n", end - start, size);
    }
}

/*
 * global_sumB: Butterfly (all-to-all) tree-based reduction
 *
 * Strategy (Figure 3.8 / Figure 1.1 from the assignment):
 *   There are log2(size) phases.  In each phase p, every process XORs its
 *   rank with 2^p to find its "partner," then they swap partial sums.
 *   After log2(size) phases every process holds the global sum.
 *
 * Example with 8 processes (3 phases):
 *   Phase 0 (stride 1): 0<->1, 2<->3, 4<->5, 6<->7
 *   Phase 1 (stride 2): 0<->2, 1<->3, 4<->6, 5<->7
 *   Phase 2 (stride 4): 0<->4, 1<->5, 2<->6, 3<->7
 *
 * Each exchange: one MPI_Ssend + one MPI_Recv per process per phase.
 * Total phases: log2(size)  →  much better than the O(N) of version A.
 */
void global_sumB(double* result, int rank, int size, double my_value)
{
    double start, end;
    double received;
    int phase, partner, stride;
    MPI_Status status;

    start = MPI_Wtime();

    *result = my_value; /* start with own value */

    /* log2(size) phases: stride doubles each phase (1, 2, 4, 8, ...) */
    for (stride = 1; stride < size; stride *= 2) {
        partner = rank ^ stride; /* XOR with current stride to find partner */

        /*
         * Every process sends its current partial sum to its partner AND
         * receives the partner's partial sum.  We send first on odd phases
         * (or based on rank bit) to avoid deadlock — using synchronous send
         * means we need a consistent ordering.
         *
         * Simple deadlock-safe rule:
         *   Lower-rank partner sends first, higher-rank partner receives first.
         */
        if (rank < partner) {
            MPI_Ssend(result,   1, MPI_DOUBLE, partner, 0, MPI_COMM_WORLD);
            MPI_Recv(&received, 1, MPI_DOUBLE, partner, 0, MPI_COMM_WORLD, &status);
        } else {
            MPI_Recv(&received, 1, MPI_DOUBLE, partner, 0, MPI_COMM_WORLD, &status);
            MPI_Ssend(result,   1, MPI_DOUBLE, partner, 0, MPI_COMM_WORLD);
        }

        *result += received; /* accumulate partner's partial sum */
    }

    end = MPI_Wtime();

    if (rank == 0) {
        printf("[global_sumB] Time: %.6f seconds  (size=%d)\n", end - start, size);
    }
}
