all: matrix_vec_mult_omp

matrix_vec_mult_omp: matrix_vec_mult_omp.o matrix_functions.o
	gcc -Wall -fopenmp matrix_vec_mult_omp.o matrix_functions.o -o matrix_vec_mult_omp

matrix_vec_mult_omp.o: matrix_vec_mult_omp.c ../common/matrix_functions.h
	gcc -Wall -fopenmp -c matrix_vec_mult_omp.c -o matrix_vec_mult_omp.o

# matrix functions
matrix_functions.o: ../common/matrix_functions.c ../common/matrix_functions.h
	gcc -c ../common/matrix_functions.c

clean:
	rm -rf *.o matrix_vec_mult_omp