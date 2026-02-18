set terminal pngcairo enhanced size 1200,800
set output 'comparison.png'
set title 'Сравнение времени передачи на разных уровнях коммуникационной среды'
set xlabel 'Размер сообщения (байты)'
set ylabel 'Время передачи (секунды)'
set logscale x
set logscale y
set grid

plot 'numa_results/level1_memory.txt' using 1:2 with linespoints title 'Внутри процессора (память)', \
     'numa_results/level2_qpi.txt' using 1:2 with linespoints title 'Через QPI', \
     'numa_results/level3_infiniband.txt' using 1:2 with linespoints title 'Через InfiniBand'

set output 'bandwidth_comparison.png'
set ylabel 'Пропускная способность (МБ/с)'
unset logscale y

plot 'numa_results/level1_memory.txt' using 1:($1/$2/1e6) with linespoints title 'Внутри процессора', \
     'numa_results/level2_qpi.txt' using 1:($1/$2/1e6) with linespoints title 'Через QPI', \
     'numa_results/level3_infiniband.txt' using 1:($1/$2/1e6) with linespoints title 'InfiniBand'