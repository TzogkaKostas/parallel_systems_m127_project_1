#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../common/timer.h"
#include "../common/matrix_functions.h"
#include <pthread.h>


#define HELP_MESSAGE "Usage: %s -n <Linear System size> [-p <Use of Parallel algorithm> -t <number of threads>]\n"


int parse_arguments(int argc, char* argv[], int *_size, int *_use_parallel_algorithm, int *_num_of_threads) {
   for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
			printf(HELP_MESSAGE, argv[0]);
			return 1;
		} 
		else if (strcmp(argv[i], "-n") == 0) {
			*_size = atoi(argv[i+1]);
		}
		else if (strcmp(argv[i], "-p") == 0) {
			*_use_parallel_algorithm = 1;
		}
		else if (strcmp(argv[i], "-t") == 0) {
			*_num_of_threads = atoi(argv[i+1]);
		}
	}

	printf("Linear System size:%d\nNumber of Threads:%d\nAlgorithm:%s\n", 
			*_size, *_num_of_threads, *_use_parallel_algorithm  ? "Parallel" : "Serial");

	if (*_size <= 0 || (*_use_parallel_algorithm && *_num_of_threads <= 0) ) {
		printf(HELP_MESSAGE, argv[0]);
		return 2;
	}

	printf("Linear System size:%d\nNumber of Threads:%d\nAlgorithm:%s\n", 
			*_size, *_num_of_threads, *_use_parallel_algorithm  ? "Parallel" : "Serial");

	return 0;
}

void gauss_elimination(double *matrix_A, double *vector_x , double *vector_b, int size) {
	int i, j, k;
	double ratio;
	for (i = 0; i < size - 1; i++) {
		for (j = i + 1; j < size; j++) {
			ratio = matrix_A[j*size + i]/matrix_A[i*size + i];
			for (k = i; k < size; k++)
				matrix_A[j*size + k] -= (ratio*matrix_A[i*size + k]);
			vector_b[j] -= (ratio*vector_b[i]);
		}
	}
}

void back_substitution(double *matrix_A, double *vector_x , double *vector_b, int size) {
	int row, col;

	for (row = size-1; row >= 0; row--) {
		vector_x[row] = vector_b[row];
		for (col = row+1; col < size; col++)
			vector_x[row] -= matrix_A[row*size + col]*vector_x[col];
		vector_x[row] /= matrix_A[row*size + row];
	}
}

void solve_linear_system(double *matrix_A, double *vector_x , double *vector_b, int size) {
	gauss_elimination(matrix_A, vector_x, vector_b, size);
	back_substitution(matrix_A, vector_x, vector_b, size);
}

void gauss_elimination_omp(double *matrix_A, double *vector_x , double *vector_b, int size, int num_of_threads) {
	int i, j, k;
	double ratio;

# 	pragma omp parallel for num_threads(num_of_threads) default(none) \
		private(i, j, k, ratio) shared(matrix_A, vector_x, vector_b, size) \
		// schedule(dynamic, 1)
	for (i = 0; i < size - 1; i++) {
		for (j = i + 1; j < size; j++) {
			ratio = matrix_A[j*size + i]/matrix_A[i*size + i];
			for (k = i; k < size; k++)
				matrix_A[j*size + k] -= (ratio*matrix_A[i*size + k]);
			vector_b[j] -= (ratio*vector_b[i]);
		}
	}
}

void back_substitution_omp(double *matrix_A, double *vector_x , double *vector_b, int size, int num_of_threads) {
	int row, col;

	for (row = size-1; row >= 0; row--) {
		vector_x[row] = vector_b[row];
		for (col = row+1; col < size; col++)
			vector_x[row] -= matrix_A[row*size + col]*vector_x[col];
		vector_x[row] /= matrix_A[row*size + row];
	}
}

void solve_linear_system_omp(double *matrix_A, double *vector_x , double *vector_b, int size, int num_of_threads) {
	gauss_elimination_omp(matrix_A, vector_x, vector_b, size, num_of_threads);
	back_substitution_omp(matrix_A, vector_x, vector_b, size, num_of_threads);
}

int main(int argc, char* argv[]) {
	double start, finish;
	double *matrix_A = NULL, *vector_x = NULL, *vector_b = NULL;
    int linear_system_size = 0;
    int use_parallel_algorithm = 0;
    int num_of_threads = 0;

	if (parse_arguments(argc, argv, &linear_system_size, &use_parallel_algorithm,
                            &num_of_threads) != 0)
		return 1;

	// double matrix_A[9] = {2, -3, 0, 4, -5, 1, 2, -1, -3};
	// double vector_b[3] = {3, 7, 5};
	// double vector_x[3] = {0, 0, 0};

	initialize_matrix(&matrix_A, linear_system_size, linear_system_size);
	initialize_vector(&vector_x, linear_system_size);
	initialize_vector(&vector_b, linear_system_size);

	generate_matrix_rounded(matrix_A, linear_system_size, linear_system_size, 10);
	generate_vector_rounded(vector_b, linear_system_size, 10);

	print_matrix(matrix_A, linear_system_size, linear_system_size);
	print_column_vector(vector_x, linear_system_size);
	print_column_vector(vector_b, linear_system_size);

	GET_TIME(start);
    if (use_parallel_algorithm) {
		solve_linear_system_omp(matrix_A, vector_x, vector_b, linear_system_size, num_of_threads);
    }
    else {
		solve_linear_system(matrix_A, vector_x, vector_b, linear_system_size);
    }
	GET_TIME(finish);

	print_matrix(matrix_A, linear_system_size, linear_system_size);
	print_column_vector(vector_x, linear_system_size);
	print_column_vector(vector_b, linear_system_size);
	printf("Execution time:%f seconds\n", finish - start);

	return 0;
}