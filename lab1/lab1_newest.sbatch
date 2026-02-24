#!/bin/bash
#SBATCH -J ovs_lab1_s13
#SBATCH -n 2

RESULTS_DIR="experiment_results"
mkdir -p $RESULTS_DIR

SIZES="1 8 64 512 4096 32768 262144 1048576 4194304 16777216 33554432 67108864"
ITERATIONS=1000

mpicc -O3 -o mpi_benchmark lab1.c

echo "=== Тест 1: Внутри одного процессора ==="
for size in $SIZES; do
    echo "Размер: $size байт"
    mpirun -np 2 numactl --cpunodebind=0 --membind=0 ./mpi_benchmark $ITERATIONS $size | grep -v "^!!" >> $RESULTS_DIR/inside_cpu.txt
done

echo "=== Тест 2: Через QPI (между процессорами) ==="
for size in $SIZES; do
    echo "Размер: $size байт"
    mpirun -np 2 --map-by ppr:1:socket ./mpi_benchmark $ITERATIONS $size | grep -v "^!!" >> $RESULTS_DIR/across_qpi.txt
done

echo "=== Тест 3: Через сеть ==="
for size in $SIZES; do
    echo "Размер: $size байт"
    mpirun -np 2 --map-by ppr:1:node ./mpi_benchmark $ITERATIONS $size | grep -v "^!!" >> $RESULTS_DIR/across_network.txt
done
