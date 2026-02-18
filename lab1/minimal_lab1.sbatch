#!/bin/bash
#SBATCH -N 2
#SBATCH -n 2
#SBATCH -t 00:10:00

mpicc -O3 -o bench lab1.c

# Простые тесты для трех уровней
echo "=== ПАМЯТЬ ==="
srun -N 1 -n 2 numactl --cpunodebind=0 ./bench 1000 1048576

echo "=== QPI ==="
srun -N 1 -n 2 numactl --cpunodebind=0,1 ./bench 1000 1048576

echo "=== СЕТЬ ==="
srun -N 2 -n 2 ./bench 1000 1048576