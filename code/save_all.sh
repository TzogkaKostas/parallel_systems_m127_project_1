#!/bin/bash

for i in {1..7}
do
	printf "####################### Assignment 1.$i #######################\n"

    cd assignment_1_$i/
    cp output/* ../../report/experiments_local_pc
    cd ..

	printf "###############################################################\n\n\n"
done

