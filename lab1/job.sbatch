#!/bin/bash
#SBATCH -J mpi_benchmark
#SBATCH -o results_%j.out
#SBATCH -e results_%j.err
#SBATCH -N 2
#SBATCH -n 16
#SBATCH --ntasks-per-node=8
#SBATCH -t 00:30:00

# Компиляция
mpicc -O3 -o mpi_benchmark lab1.c

# Размеры сообщений для тестирования (в байтах)
MESSAGE_SIZES="1 8 64 512 4096 32768 262144 1048576 4194304 16777216 33554432 67108864"

# Количество итераций
ITERATIONS=100

# Файл с результатами
RESULTS_FILE="results_${SLURM_JOB_ID}.txt"
echo "# Message_Size_Bytes Average_Time_Seconds" > $RESULTS_FILE

# Привязка процессов к ядрам через numactl
for size in $MESSAGE_SIZES; do
    echo "Testing message size: $size bytes"
    
    # Для NUMA узлов с QPI
    # Запуск с привязкой к разным процессорам для тестирования QPI
    if [ $size -lt 1048576 ]; then
        # Малые сообщения - тестируем разные уровни
        # 1. Внутри одного процессора (кэш/память)
        echo "Testing inside same CPU..." | tee -a $RESULTS_FILE
        mpirun -np 2 numactl --cpunodebind=0 ./mpi_benchmark $ITERATIONS $size >> $RESULTS_FILE
        
        # 2. Между разными процессорами через QPI
        echo "Testing across QPI..." | tee -a $RESULTS_FILE
        mpirun -np 2 numactl --cpunodebind=0,1 ./mpi_benchmark $ITERATIONS $size >> $RESULTS_FILE
        
        # 3. Между разными узлами через сеть
        echo "Testing across network..." | tee -a $RESULTS_FILE
        mpirun -np 2 --map-by node ./mpi_benchmark $ITERATIONS $size >> $RESULTS_FILE
    else
        # Большие сообщения - только для сети
        mpirun -np 2 --map-by node ./mpi_benchmark $ITERATIONS $size >> $RESULTS_FILE
    fi
done

echo "Tests completed. Results in $RESULTS_FILE"