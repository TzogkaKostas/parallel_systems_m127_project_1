all: matrix_vec_mult_omp

matrix_vec_mult_omp.o: matrix_vec_mult_omp.c
	gcc -Wall -fopenmp -c matrix_vec_mult_omp.c -o matrix_vec_mult_omp.o

matrix_vec_mult_omp: matrix_vec_mult_omp.o
	gcc -Wall -fopenmp matrix_vec_mult_omp.o -o matrix_vec_mult_omp

clean:
	rm -rf *.o matrix_vec_mult_omp