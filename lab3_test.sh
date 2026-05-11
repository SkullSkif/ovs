#!/bin/bash

EXEC="./l3"

for ((i=10; i<=100; i=i+5)); do
    echo "$i $($EXEC $i 1 2 3 0.01)" >> l3_test
done