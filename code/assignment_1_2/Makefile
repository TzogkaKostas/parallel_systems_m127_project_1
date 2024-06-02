all: matrix_mult_pthreads false_sharing_matrix_mult_pthreads

matrix_mult_pthreads: matrix_mult_pthreads.o matrix_functions.o
	gcc -Wall matrix_mult_pthreads.o matrix_functions.o -o matrix_mult_pthreads -lpthread

matrix_mult_pthreads.o: matrix_mult_pthreads.c ../common/matrix_functions.h
	gcc -Wall -c matrix_mult_pthreads.c -o matrix_mult_pthreads.o -lpthread

false_sharing_matrix_mult_pthreads: false_sharing_matrix_mult_pthreads.o matrix_functions.o
	gcc -Wall false_sharing_matrix_mult_pthreads.o matrix_functions.o -o false_sharing_matrix_mult_pthreads -lpthread

false_sharing_matrix_mult_pthreads.o: matrix_mult_pthreads.c ../common/matrix_functions.h
	gcc -Wall -c matrix_mult_pthreads.c -o false_sharing_matrix_mult_pthreads.o -DFALSE_SHARING

# matrix functions
matrix_functions.o: ../common/matrix_functions.c ../common/matrix_functions.h
	gcc -c ../common/matrix_functions.c

clean:
	rm -rf *.o matrix_mult_pthreads false_sharing_matrix_mult_pthreads