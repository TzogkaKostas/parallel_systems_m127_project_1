all: gauss_elimination

gauss_elimination: gauss_elimination.o matrix_functions.o
	gcc -Wall -fopenmp gauss_elimination.o matrix_functions.o -o gauss_elimination

gauss_elimination.o: gauss_elimination.c ../common/matrix_functions.h
	gcc -Wall -fopenmp -c gauss_elimination.c -o gauss_elimination.o

# matrix functions
matrix_functions.o: ../common/matrix_functions.c ../common/matrix_functions.h
	gcc -c ../common/matrix_functions.c

clean:
	rm -rf *.o gauss_elimination