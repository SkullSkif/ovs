# Установка терминала
set terminal pngcairo enhanced font 'Arial,12' size 1200,800
set output 'comparison.png'

# Явно указываем десятичный разделитель
set decimalsign locale "C"

# Заголовок и подписи осей
set title 'Сравнение производительности передачи данных' font 'Arial,14'
set xlabel 'Размер (байты)' font 'Arial,12'
set ylabel 'Время (мс)' font 'Arial,12'

# Логарифмическая шкала
set logscale xy

# Сетка
set grid

# Формат меток
set format x '10^{%L}'
set format y '%.2f'

# Легенда
set key top left

# Читаем данные с явной конвертацией строк в числа
plot '< cat across_network.txt' using (real($1)):(real($2)*1000) with linespoints pointtype 7 linewidth 2 linecolor rgb '#FF0000' title 'Across Network', \
     '< cat across_qpi.txt' using (real($1)):(real($2)*1000) with linespoints pointtype 9 linewidth 2 linecolor rgb '#00AA00' title 'Across QPI', \
     '< cat inside_cpu.txt' using (real($1)):(real($2)*1000) with linespoints pointtype 5 linewidth 2 linecolor rgb '#0000FF' title 'Inside CPU'