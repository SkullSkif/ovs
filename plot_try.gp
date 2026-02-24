#!/usr/bin/gnuplot -persist

# Настройка вывода
set terminal pngcairo enhanced size 1200,800 font "Arial,12"
set output 'mpi_benchmark_comparison.png'

# Заголовок и подписи осей
set title "Сравнение времени передачи сообщений MPI" font "Arial,16"
set xlabel "Размер сообщения (байты)" font "Arial,14"
set ylabel "Среднее время передачи (секунды)" font "Arial,14"

# Логарифмическая шкала только для X
set logscale x
unset logscale y

# Сетка
set grid xtics ytics lt 1 lc rgb "#cccccc" lw 1

# Формат меток на оси X
set format x "10^{%L}"

# Легенда
set key top left box opaque

# Просто строим график, игнорируя предупреждения
plot 'experiment_results/inside_cpu.txt' using 1:2 with linespoints \
     linewidth 2 pointtype 7 pointsize 1.5 linecolor rgb "#4169E1" title "Внутри одного процессора", \
     'experiment_results/across_qpi.txt' using 1:2 with linespoints \
     linewidth 2 pointtype 9 pointsize 1.5 linecolor rgb "#FF6347" title "Через QPI", \
     'experiment_results/across_network.txt' using 1:2 with linespoints \
     linewidth 2 pointtype 5 pointsize 1.5 linecolor rgb "#32CD32" title "Через сеть"