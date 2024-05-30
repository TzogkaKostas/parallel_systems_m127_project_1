
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../common/timer.h"
#include "../common/matrix_functions.h"

#define HELP_MESSAGE "Usage: %s -m <rows> -n <columns> -p <number of threads>\n"


int parse_arguments(int argc, char* argv[], int *rows_M, int *cols_N, int *num_of_threads) {
   for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
			printf(HELP_MESSAGE, argv[0]);
			return 1;
		} 
		else if (strcmp(argv[i], "-m") == 0) {
			*rows_M = atoi(argv[i+1]);
		}
		else if (strcmp(argv[i], "-n") == 0) {
			*cols_N = atoi(argv[i+1]);
		}
		else if (strcmp(argv[i], "-p") == 0) {
			*num_of_threads = atoi(argv[i+1]);
		}
	}

	if (*rows_M <= 0 || *cols_N <= 0 || *num_of_threads <= 0) {
		printf(HELP_MESSAGE, argv[0]);
		return 2;
	}

	printf("rows_M: %d\ncols_N: %d\nNumber of Threads: %d\n", *rows_M, *cols_N, *num_of_threads);

	return 0;
}

void* matrix_multiplication_omp(double matrix_A[], double vector_x[],
						double vector_y[], int m, int n, int num_of_threads) {

	int i, j;
	// double temp;
	double sum;

# 	pragma omp parallel for num_threads(num_of_threads) default(none) \
		private(i, j, sum) shared(matrix_A, vector_x, vector_y, m, n) \
		schedule(dynamic, 1)
	for (i = 0; i < m; i++) {
		// vector_y[i] = 0.0;
		sum = 0.0;
		for (j = i; j < n; j++) {
			// temp = matrix_A[i*n+j]*vector_x[j];
			// vector_y[i] += temp;
			sum += matrix_A[i*n+j]*vector_x[j];
		}
		vector_y[i] = sum;
	}

	return NULL;
}

int main(int argc, char* argv[]) {
	double start, finish;

	int num_of_threads, rows_M, cols_N;
	double *matrix_A = NULL, *vector_x = NULL, *vector_y = NULL;

	if (parse_arguments(argc, argv, &rows_M, &cols_N, &num_of_threads) != 0)
		return 1;

	initialize_matrix(&matrix_A, rows_M, cols_N);
	initialize_vector(&vector_x, cols_N);
	initialize_vector(&vector_y, rows_M);

	generate_upper_triangular_matrix(matrix_A, rows_M, cols_N);
	generate_vector(vector_x, rows_M);

	GET_TIME(start);

	matrix_multiplication_omp(matrix_A, vector_x, vector_y, rows_M, cols_N, num_of_threads);

	GET_TIME(finish);

	print_matrix(matrix_A, rows_M, cols_N);
	print_column_vector(vector_x, cols_N);
	print_column_vector(vector_y, rows_M);
	printf("Execution time: %f seconds\n", finish - start);


	free_matrix(matrix_A);
	free_vector(vector_x);
	free_matrix(vector_y);

	return 0;
}