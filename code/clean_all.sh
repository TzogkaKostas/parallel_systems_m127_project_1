#!/bin/bash

for i in {1..7}
do
	printf "####################### Assignment 1.$i #######################\n"

    cd assignment_1_$i/
    make clean
    rm -rf output/*
    cd ..

	printf "###############################################################\n\n\n"
done

