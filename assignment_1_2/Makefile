all: matrix_mult_pthreads false_sharing_matrix_mult_pthreads

matrix_mult_pthreads: matrix_mult_pthreads.c
	gcc -Wall matrix_mult_pthreads.c -o matrix_mult_pthreads -lpthread

false_sharing_matrix_mult_pthreads: matrix_mult_pthreads.c
	gcc -Wall matrix_mult_pthreads.c -o false_sharing_matrix_mult_pthreads -lpthread -DFALSE_SHARING

clean:
	rm -rf matrix_mult_pthreads false_sharing_matrix_mult_pthreads