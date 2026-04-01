#!/bin/bash
#SBATCH --job-name=gsum_experiment
#SBATCH --account=YOUR_ACCOUNT       # <-- replace with your Expanse account
#SBATCH --partition=compute
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=16
#SBATCH --time=00:10:00
#SBATCH --output=gsum_out_%j.txt
#SBATCH --error=gsum_err_%j.txt

module load cpu/0.15.4
module load gcc/10.2.0
module load openmpi/4.1.1

# Run with 2, 4, 8, and 16 processes
for NP in 2 4 8 16; do
    echo "========================================"
    echo "Running with NP=$NP processes"
    echo "========================================"
    mpirun -n $NP ./driver
    echo ""
done
