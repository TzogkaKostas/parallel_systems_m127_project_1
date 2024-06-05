all: merge_sort

merge_sort: merge_sort.o matrix_functions.o
	gcc -Wall -fopenmp merge_sort.o matrix_functions.o -o merge_sort -lm

merge_sort.o: merge_sort.c ../common/matrix_functions.h
	gcc -Wall -fopenmp -c merge_sort.c -o merge_sort.o

# matrix functions
matrix_functions.o: ../common/matrix_functions.c ../common/matrix_functions.h
	gcc -c ../common/matrix_functions.c

clean:
	rm -rf *.o merge_sort