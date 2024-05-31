#!/bin/bash

for i in {1..6}
do
	echo -e "####################### Assignment 1_$i #######################"

    cd assignment_1_$i/
    make clean
    make
    python3 run_tests_1_$i.py
    cd ..

    echo -e ""
done

