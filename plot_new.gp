#!/usr/bin/env gnuplot

set terminal pngcairo enhanced size 1200,800

# График 1: Время передачи
set output 'experiment_results/time.png'
set title 'Время передачи сообщений'
set xlabel 'Размер (байты)'
set ylabel 'Время (с)'
set logscale xy
set grid
set key top left

plot 'experiment_results/inside_cpu.txt' using 1:2 with linespoints title 'Память', \
     'experiment_results/across_qpi.txt' using 1:2 with linespoints title 'QPI', \
     'experiment_results/across_network.txt' using 1:2 with linespoints title 'Сеть'

# График 2: Пропускная способность
set output 'experiment_results/bandwidth.png'
set title 'Пропускная способность'
set ylabel 'МБ/с'
unset logscale y

plot 'experiment_results/inside_cpu.txt' using 1:($1/$2/1e6) with linespoints title 'Память', \
     'experiment_results/across_qpi.txt' using 1:($1/$2/1e6) with linespoints title 'QPI', \
     'experiment_results/across_network.txt' using 1:($1/$2/1e6) with linespoints title 'Сеть'