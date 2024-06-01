#!/bin/bash

for i in {1..6}
do
	printf "####################### Assignment 1.$i #######################\n"

    cd assignment_1_$i/
    make clean
    make
    python3 run_tests_1_$i.py
    cd ..

	printf "###############################################################\n\n\n"
done

