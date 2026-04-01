#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>
#include "functions.h"


static int is_power_of_two(int n)
{
    return (n > 0) && ((n & (n - 1)) == 0);
}

int main(int argc, char **argv)
{
    int rank, size, value;
    double sumA, sumB;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (!is_power_of_two(size)) {
        if (rank == 0) {
            fprintf(stderr,
                "ERROR: Number of processes must be a power of 2 "
                "(got %d). Exiting.\n", size);
        }
        MPI_Finalize();
        exit(EXIT_FAILURE);
    }

    value = rank;

    global_sumA(&sumA, rank, size, (double)value);
    printf("[global_sumA] Process %d has Sum = %f\n", rank, sumA);

    MPI_Barrier(MPI_COMM_WORLD); 

    global_sumB(&sumB, rank, size, (double)value);
    printf("[global_sumB] Process %d has Sum = %f\n", rank, sumB);

    MPI_Finalize();
    return 0;
}
