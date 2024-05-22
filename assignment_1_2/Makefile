all: matrix_mult_pthreads

matrix_mult_pthreads.o: matrix_mult_pthreads.c
	gcc -Wall -c matrix_mult_pthreads.c -o matrix_mult_pthreads.o

matrix_mult_pthreads: matrix_mult_pthreads.o
	gcc -Wall matrix_mult_pthreads.o -o matrix_mult_pthreads -lpthread

clean:
	rm -rf *.o matrix_mult_pthreads