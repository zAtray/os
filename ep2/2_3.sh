#!/bin/bash

a=1
b=1

echo -n "$a $b "

for ((i=3;i<=20;i++))
do
    c=$((a+b))
    echo -n "$c "
    a=$b
    b=$c
done

echo
