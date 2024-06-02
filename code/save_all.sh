#!/bin/bash

for i in {1..6}
do
	printf "####################### Assignment 1.$i #######################\n"

    cd assignment_1_$i/
    cp output/* ../../report/experiments
    cd ..

	printf "###############################################################\n\n\n"
done

