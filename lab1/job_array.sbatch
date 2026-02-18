#!/bin/bash
#SBATCH -J mpi_bench_array
#SBATCH -o array_%A_%a.out
#SBATCH -e array_%A_%a.err
#SBATCH -N 2
#SBATCH -n 16
#SBATCH --ntasks-per-node=8
#SBATCH -t 01:00:00
#SBATCH --array=0-2

mpicc -O3 -o mpi_benchmark lab1.c

# Размеры сообщений для тестирования
SIZES=(1 8 64 512 4096 32768 262144 1048576 4194304 16777216 33554432 67108864)
LEVELS=("memory" "qpi" "network")

LEVEL=${LEVELS[$SLURM_ARRAY_TASK_ID]}
ITERATIONS=100

# Создаем директорию для результатов
RESULTS_DIR="array_results"
mkdir -p $RESULTS_DIR

case $LEVEL in
    "memory")
        # Внутри одного CPU
        for size in ${SIZES[@]}; do
            srun -N 1 -n 2 --ntasks-per-node=2 numactl --cpunodebind=0 ./mpi_benchmark $ITERATIONS $size >> $RESULTS_DIR/memory_${SLURM_ARRAY_JOB_ID}.txt
        done
        ;;
    "qpi")
        # Через QPI
        for size in ${SIZES[@]}; do
            srun -N 1 -n 2 --ntasks-per-node=2 numactl --cpunodebind=0,1 ./mpi_benchmark $ITERATIONS $size >> $RESULTS_DIR/qpi_${SLURM_ARRAY_JOB_ID}.txt
        done
        ;;
    "network")
        # Через сеть
        for size in ${SIZES[@]}; do
            srun -N 2 -n 2 --ntasks-per-node=1 ./mpi_benchmark $ITERATIONS $size >> $RESULTS_DIR/network_${SLURM_ARRAY_JOB_ID}.txt
        done
        ;;
esac