#!/bin/bash

# --- Настройки ---
# Количество повторений для каждого файла и алгоритма
X=5
# Ширина контейнера
BIN_WIDTH=1024
# Список файлов (укажите свои названия файлов здесь)
FILES=("gen500.out" "gen1000.out" "gen1500.out" "gen2000.out" "gen2500.out" "gen3000.out" "gen3500.out" "gen4000.out" "gen4500.out" "gen5000.out")
# Название исполняемого файла
EXEC="./l2"

# Проверка, существует ли исполняемый файл
if [ ! -f "$EXEC" ]; then
    echo "Ошибка: Файл $EXEC не найден!"
    exit 1
fi

# Цикл по файлам
for file in "${FILES[@]}"; do

    # Вложенный цикл для запуска X раз
    for ((i=1; i<=X; i++)); do
        echo "$i $($EXEC "$file" $BIN_WIDTH FFDH)" >> ffdh

        echo "$i $($EXEC "$file" $BIN_WIDTH NFDH)" >> nfdh
    done
done