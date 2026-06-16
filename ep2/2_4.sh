#!/bin/bash

count()
{
    file_num=0
    dir_num=0

    for item in *
    do
        if [ -f "$item" ]; then
            file_num=$((file_num+1))

        elif [ -d "$item" ]; then
            dir_num=$((dir_num+1))
        fi
    done

    echo "文件数量：$file_num"
    echo "目录数量：$dir_num"
}

count
