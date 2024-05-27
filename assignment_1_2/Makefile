all: matrix_mult_pthreads

matrix_mult_pthreads: matrix_mult_pthreads.c
	gcc -Wall matrix_mult_pthreads.c -o matrix_mult_pthreads -lpthread

clean:
	rm -rf matrix_mult_pthreads