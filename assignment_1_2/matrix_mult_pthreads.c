
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "../common/timer.h"

#define HELP_MESSAGE "Usage: %s -m <rows> -n <columns> -p <number of threads>\n"

int num_of_threads, rows_M, cols_N;
double *matrix_A = NULL, *matrix_B = NULL, *matrix_C = NULL;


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

void initialize_matrix(double *matrix[], int m, int n) {
	if (m <= 0 || n <= 0) {
		printf("%s: m <= 0 || n <= 0\n", __PRETTY_FUNCTION__);
		return;
	}

	*matrix = malloc(m*n*sizeof(double));
}

void generate_matrix(double matrix[], int m, int n) {
	int i, j;

	if (!matrix || m <= 0 || n <= 0) {
		printf("%s: !matrix || m <= 0 || n <= 0\n", __PRETTY_FUNCTION__);
		return;
	}

	for (i = 0; i < m; i++)
		for (j = 0; j < n; j++)
			matrix[i*n+j] = random()/((double) RAND_MAX);
}

void print_matrix(double matrix[], int m, int n) {
	int   i, j;

	if (!matrix || m <= 0 || n <= 0) {
		printf("%s: !matrix || m <= 0 || n <= 0\n", __PRETTY_FUNCTION__);
		return;
	}

	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++)
			printf("%6.3f ", matrix[i*n + j]);
		printf("\n");
	}
	printf("\n");
}

void free_matrix(double matrix[]) {
	free(matrix);
}

void* _matrix_multiplication(void* rank) {
	long my_rank = (long) rank;
	int local_m = rows_M/num_of_threads; 
	int my_first_row = my_rank*local_m;
	int my_last_row = my_first_row + local_m;
	#ifndef FALSE_SHARING
	double sum;
	#endif

	for (int i = my_first_row; i < my_last_row; i++) {
		for (int j = 0; j < rows_M; j++) {
			#ifndef FALSE_SHARING
			sum = 0.0;
			#endif
			for (int k = 0; k < cols_N; k++) {
				#ifdef FALSE_SHARING
				matrix_C[i*rows_M+j] += matrix_A[i*cols_N+k] * matrix_B[k*rows_M+j];
				#else
				sum += matrix_A[i*cols_N+k] * matrix_B[k*rows_M+j];
				#endif
			}
			#ifndef FALSE_SHARING
			matrix_C[i*rows_M+j] = sum;
			#endif
		}
	}

   return NULL;
}

void matrix_multiplication_pthreads() {
	pthread_t *thread_handles;

	thread_handles = malloc(num_of_threads*sizeof(pthread_t));

	for (long thread = 0; thread < num_of_threads; thread++) {
		pthread_create(&thread_handles[thread], NULL, 
				_matrix_multiplication, (void*) thread);
	}

	for (long thread = 0; thread < num_of_threads; thread++) {
		pthread_join(thread_handles[thread], NULL);
	}
}

int main(int argc, char* argv[]) {
	double start, finish;

	if (parse_arguments(argc, argv, &rows_M, &cols_N, &num_of_threads) != 0)
		return 1;

	initialize_matrix(&matrix_A, rows_M, cols_N);
	initialize_matrix(&matrix_B, cols_N, rows_M);
	initialize_matrix(&matrix_C, rows_M, rows_M);

	generate_matrix(matrix_A, rows_M, cols_N);
	generate_matrix(matrix_B, cols_N, rows_M);

	GET_TIME(start);

	matrix_multiplication_pthreads(matrix_A, matrix_B, matrix_C);

	GET_TIME(finish);

	// print_matrix(matrix_A, rows_M, cols_N);
	// print_matrix(matrix_B, cols_N, rows_M);
	// print_matrix(matrix_C, rows_M, rows_M);
	printf("Execution time: %f seconds\n", finish - start);


	free_matrix(matrix_A);
	free_matrix(matrix_B);
	free_matrix(matrix_C);

	return 0;
}