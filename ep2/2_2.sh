#!/bin/bash

echo "请输入年份："
read year

if [ $((year % 400)) -eq 0 ]; then
    echo "$year 是闰年"

elif [ $((year % 4)) -eq 0 ] && [ $((year % 100)) -ne 0 ]; then
    echo "$year 是闰年"

else
    echo "$year 不是闰年"
fi
