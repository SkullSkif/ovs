# plot.gp - построение графиков для лабораторной работы 3
set datafile separator ";"
set key outside right top
set grid

# ---------- функция для фильтрации данных ----------
# столбцы: 1=μ, 2=λ, 3=m, 4=n, 5=θ, 6=T

# ---------- 1. Зависимость θ(n) для разных λ при фиксированных μ и m ----------
set term pdfcairo size 8,6
set output "theta_vs_n.pdf"
set xlabel "n (минимальное число работоспособных ЭМ)"
set ylabel "θ_n (среднее время безотказной работы)"
set logscale y
set title "Зависимость θ от n"

# Пример для μ=1, m=1
plot "l5_newest_all" using 4:($1==1 && $3==1 && $2==1e-7 ? $5 : 1/0) with linespoints title "λ=1e-7", \
     "" using 4:($1==1 && $3==1 && $2==1e-6 ? $5 : 1/0) with linespoints title "λ=1e-6", \
     "" using 4:($1==1 && $3==1 && $2==1e-5 ? $5 : 1/0) with linespoints title "λ=1e-5"

# Для других μ и m можно создать аналогичные графики (цикл ниже)
set output "theta_vs_n_all.pdf"
set multiplot layout 2,2 title "θ(n) для различных μ и m"
do for [mu in "1 10 100 1000"] {
    do for [m in "1 2 3"] {
        set title sprintf("μ=%s, m=%s", mu, m)
        plot "l5_newest_all" using 4:($1==mu && $3==m && $2==1e-7 ? $5 : 1/0) with linespoints title "λ=1e-7", \
             "" using 4:($1==mu && $3==m && $2==1e-6 ? $5 : 1/0) with linespoints title "λ=1e-6", \
             "" using 4:($1==mu && $3==m && $2==1e-5 ? $5 : 1/0) with linespoints title "λ=1e-5"
    }
}
unset multiplot
set output

# ---------- 2. Зависимость T(n) ----------
set output "T_vs_n.pdf"
set ylabel "T_n (среднее время восстановления)"
unset logscale
set title "Зависимость T от n"

plot "l5_newest_all" using 4:($1==1 && $3==1 && $2==1e-7 ? $6 : 1/0) with linespoints title "μ=1,m=1,λ=1e-7", \
     "" using 4:($1==1 && $3==1 && $2==1e-6 ? $6 : 1/0) with linespoints title "μ=1,m=1,λ=1e-6", \
     "" using 4:($1==1 && $3==1 && $2==1e-5 ? $6 : 1/0) with linespoints title "μ=1,m=1,λ=1e-5"

# (аналогично можно построить для всех μ,m)

# ---------- 3. Зависимость θ от λ (при фиксированных n, μ, m) ----------
set output "theta_vs_lambda.pdf"
set xlabel "λ"
set logscale x
set ylabel "θ_n"
set title "Зависимость θ от λ (n=65527, μ=1, m=1)"
plot "l5_newest_all" using 2:($1==1 && $3==1 && $4==65527 ? $5 : 1/0) with linespoints title "n=65527", \
     "" using 2:($1==1 && $3==1 && $4==65536 ? $5 : 1/0) with linespoints title "n=65536"

# Аналогично T vs λ
set output "T_vs_lambda.pdf"
set ylabel "T_n"
unset logscale y
set title "Зависимость T от λ (n=65527, μ=1, m=1)"
plot "l5_newest_all" using 2:($1==1 && $3==1 && $4==65527 ? $6 : 1/0) with linespoints title "n=65527", \
     "" using 2:($1==1 && $3==1 && $4==65536 ? $6 : 1/0) with linespoints title "n=65536"

# ---------- 4. Зависимость θ и T от μ и от m ----------
# (можно построить аналогично, меняя условия фильтрации)

# Для полного набора графиков запустите скрипт – он создаст несколько pdf.