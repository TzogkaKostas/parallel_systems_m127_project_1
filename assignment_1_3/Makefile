all: matrix_vec_mult_omp

matrix_vec_mult_omp: matrix_vec_mult_omp.c
	gcc -Wall -fopenmp matrix_vec_mult_omp.c -o matrix_vec_mult_omp

clean:
	rm -rf matrix_vec_mult_omp