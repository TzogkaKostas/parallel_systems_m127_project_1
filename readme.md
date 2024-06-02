
# How to run the code
1. Enter the code directory: $ cd code
2. Run the automated bash script: $ ./run_all.sh

This script enters the directory of each 'assignment' directory, builds the executable(s) and runs the experiments. The results of the experiments are plotted in a table and saved as a .png file in a directory called 'output' inside each 'assignment' directory.

# Directory structure

The 'code' directory contains all the code of the repository. There is a directory for each assignment of Project 1 (assignment_1_1, assignment_1_2 etc).

Each 'assignment' directory, contains the code for the corresponding assignment, a makefile to build the executable(s) and a python script that can be used to run various experiments.
The results of the python script are plotted in a table and saved as a .png file in a directory called 'output' inside each 'assignment' directory.

- Assignment 1.1
  - monte_carlo.pi: Serial approach
  - monte_carlo.pi_pthreads: Parallelization using Pthreads
  - monte_carlo.pi_omp: Parallelization using OpenMP
- Assignment 1.2
  - matrix_mult_pthreads: Matrix multiplication using Pthreads
  - false_sharing_matrix_mult_pthreads: Matrix multiplication using Pthreads but without solving the false sharing issue
- Assignment 1.3
  - matrix_vec_mult_omp: A modified version of omp_mat_vect_rand_split.c. Since Matrix A is upper triangular, there is no reason to iterate the whole matrix. Only the
        non-zero values need to be taken in consideration during the calculations.
- Assignment 1.4
  - pth_ll_rwl_readers: Readers first implementation. This gives priority to the 'reader' threads.
  - pth_ll_rwl_writers: Writers first implementation. This gives priority to the 'writer' threads.
- Assignment 1.5
  - sum_fatomic: Uses fatomic commands for the modification of the shared variable.
  - sum_mutex: Uses a pthread mutex for the modification of the shared variable.
- Assignment 1.6
- Assignment 1.7



The 'report' directory contains the results from the experiments I run on my computer and a markdown report file which analyzes the results.



