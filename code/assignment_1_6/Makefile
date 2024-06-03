all: linear_system_solver

linear_system_solver: linear_system_solver.o matrix_functions.o
	gcc -Wall -fopenmp linear_system_solver.o matrix_functions.o -o linear_system_solver

linear_system_solver.o: linear_system_solver.c ../common/matrix_functions.h
	gcc -Wall -fopenmp -c linear_system_solver.c -o linear_system_solver.o

# matrix functions
matrix_functions.o: ../common/matrix_functions.c ../common/matrix_functions.h
	gcc -c ../common/matrix_functions.c

clean:
	rm -rf *.o linear_system_solver