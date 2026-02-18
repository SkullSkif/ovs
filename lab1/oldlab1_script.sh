#!/bin/bash
# Эксперименты для NUMA кластера с QPI и InfiniBand

RESULTS_DIR="numa_results"
mkdir -p $RESULTS_DIR

# Размеры сообщений от 1 байта до 64 МБ
SIZES="1 2 4 8 16 32 64 128 256 512 1024 2048 4096 8192 16384 32768 65536 131072 262144 524288 1048576 2097152 4194304 8388608 16777216 33554432 67108864"

ITERATIONS=1000

echo "=== Эксперименты на NUMA-узлах (Intel Xeon E5620, QPI, InfiniBand) ==="

# Компиляция
mpicc -O3 -o mpi_benchmark lab1.c

# Тест 1: Внутри одного процессора (L3 кэш/память)
echo "Уровень 1: Внутри одного процессора" > $RESULTS_DIR/level1_memory.txt
for size in $SIZES; do
    if [ $size -le 33554432 ]; then  # Не тестируем очень большие на памяти
        result=$(srun -N 1 -n 2 --ntasks-per-node=2 numactl --cpunodebind=0 ./mpi_benchmark $ITERATIONS $size | grep -v "^!!")
        echo "$size $result" >> $RESULTS_DIR/level1_memory.txt
    fi
done

# Тест 2: Через QPI (между процессорами)
echo "Уровень 2: Через QPI" > $RESULTS_DIR/level2_qpi.txt
for size in $SIZES; do
    if [ $size -le 67108864 ]; then
        result=$(srun -N 1 -n 2 --ntasks-per-node=2 numactl --cpunodebind=0,1 ./mpi_benchmark $ITERATIONS $size | grep -v "^!!")
        echo "$size $result" >> $RESULTS_DIR/level2_qpi.txt
    fi
done

# Тест 3: Через InfiniBand
echo "Уровень 3: InfiniBand" > $RESULTS_DIR/level3_infiniband.txt
for size in $SIZES; do
    result=$(srun -N 2 -n 2 --ntasks-per-node=1 ./mpi_benchmark $ITERATIONS $size | grep -v "^!!")
    echo "$size $result" >> $RESULTS_DIR/level3_infiniband.txt
done

# Для SMP узлов с Gigabit Ethernet
if [ -d "/sys/class/net/eth0" ]; then
    echo "=== Эксперименты на SMP-узлах (Intel Xeon E5420, FSB, Gigabit Ethernet) ==="
    
    RESULTS_DIR_SMP="smp_results"
    mkdir -p $RESULTS_DIR_SMP
    
    # Тест для SMP (память)
    echo "Уровень 1: Внутри SMP узла (память)" > $RESULTS_DIR_SMP/level1_memory.txt
    for size in $SIZES; do
        if [ $size -le 33554432 ]; then
            result=$(srun -N 1 -n 2 --ntasks-per-node=2 numactl --cpunodebind=0 ./mpi_benchmark $ITERATIONS $size | grep -v "^!!")
            echo "$size $result" >> $RESULTS_DIR_SMP/level1_memory.txt
        fi
    done
    
    # Тест через Gigabit Ethernet
    echo "Уровень 2: Gigabit Ethernet" > $RESULTS_DIR_SMP/level2_gigabit.txt
    for size in $SIZES; do
        result=$(srun -N 2 -n 2 --ntasks-per-node=1 ./mpi_benchmark $ITERATIONS $size | grep -v "^!!")
        echo "$size $result" >> $RESULTS_DIR_SMP/level2_gigabit.txt
    done
fi

echo "Все эксперименты завершены"