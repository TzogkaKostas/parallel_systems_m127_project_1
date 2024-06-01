
# Directory structure

The 'code' directory contains all the code of the repository. There is a directory for each assignment of Project 1 (assignment_1_1, assignment_1_2 etc).

Each 'assignment' directory, contains the code for the corresponding assignment, a makefile to build the executable(s) and a python script that can be used to run various experiments.
The results of the python script are plotted in a table and saved as a .png file in a directory called 'output' inside each 'assignment' directory.

The 'report' directory contains the results from the experiments I run on my computer and a markdown report file which analyzes the results.

# How to run the code
1. enter the code directory: $ cd code
2. run the automated bash script: $ ./run_all.sh

This script enters the directory of each 'assignment' directory, builds the executable(s) and runs the experiments. The results of experiments are printed on the terminal
but also they are plotted in a table and saved as a .png file in a directory called 'output' inside each 'assignment' directory. 
