#!/bin/bash

EXEC="./l4"
FLPHI=("1" "10" "100" "1000")
FLAL=("0.0000001" "0.000001" "0.00001")
FLAM=("1" "2" "3")
FLNN=65536
FLM="1"
FLE=65527
FLPC=1
FLALF="0.00001"
FMEAN=0
FTIME=0
g_mean=0
g_time=0
mean_sum=0
time_sum=0
    echo "" > "l5_newest_all"
 for phcheck in "${FLPHI[@]}"; do
    for check in "${FLAL[@]}"; do
    for mcheck in "${FLAM[@]}"; do
    for ((i = $FLE; i <= $FLNN; i++)); do
        echo "$phcheck;$check;$mcheck;$i;$($EXEC $FLNN $check $mcheck $i $phcheck)" >> "l5_newest_all"
    done
    done;
    wait
    done;
    wait
    done;
    wait