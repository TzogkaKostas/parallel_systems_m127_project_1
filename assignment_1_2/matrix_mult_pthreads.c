
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "../common/timer.h"

#define HELP_MESSAGE "Usage: %s -m <rows of A> -n <columns of A and and rows of B> -p <columns of B> -t <number of threads>\n"

int num_of_threads, size_M, size_N, size_P;
double *matrix_A = NULL, *matrix_B = NULL, *matrix_C = NULL;


int parse_arguments(int argc, char* argv[], int *size_M, int *size_N, int *size_P, int *num_of_threads) {
   for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
			printf(HELP_MESSAGE, argv[0]);
			return 1;
		} 
		else if (strcmp(argv[i], "-m") == 0) {
			*size_M = atoi(argv[i+1]);
		}
	  	else if (strcmp(argv[i], "-n") == 0) {
			*size_N = atoi(argv[i+1]);
		}
		else if (strcmp(argv[i], "-p") == 0) {
			*size_P = atoi(argv[i+1]);
		}
		else if (strcmp(argv[i], "-t") == 0) {
			*num_of_threads = atoi(argv[i+1]);
		}
	}

	if (*size_M <= 0 || *size_N <= 0 || *size_P <= 0 || *num_of_threads <= 0) {
		printf(HELP_MESSAGE, argv[0]);
		return 2;
	}

	printf("size_M: %d\nsize_N: %d\nsize_P: %d\nNumber of Threads: %d\n", *size_M, *size_N, *size_P, *num_of_threads);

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
	int local_m = size_M/num_of_threads; 
	int my_first_row = my_rank*local_m;
	int my_last_row = my_first_row + local_m;
	#ifndef FALSE_SHARING
	double sum;
	#endif

	for (int i = my_first_row; i < my_last_row; i++) {
		for (int j = 0; j < size_P; j++) {
			#ifndef FALSE_SHARING
			sum = 0.0;
			#endif
			for (int k = 0; k < size_N; k++) {
				#ifdef FALSE_SHARING
				matrix_C[i*size_P+j] += matrix_A[i*size_N+k] * matrix_B[k*size_P+j];
				#else
				sum += matrix_A[i*size_N+k] * matrix_B[k*size_P+j];
				#endif
			}
			#ifndef FALSE_SHARING
			matrix_C[i*size_P+j] = sum;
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

	if (parse_arguments(argc, argv, &size_M, &size_N, &size_P, &num_of_threads) != 0)
		return 1;

	initialize_matrix(&matrix_A, size_M, size_N);
	initialize_matrix(&matrix_B, size_N, size_P);
	initialize_matrix(&matrix_C, size_M, size_P);

	generate_matrix(matrix_A, size_M, size_N);
	generate_matrix(matrix_B, size_N, size_P);

	GET_TIME(start);

	matrix_multiplication_pthreads(matrix_A, matrix_B, matrix_C);

	GET_TIME(finish);

	// print_matrix(matrix_A, size_M, size_N);
	// print_matrix(matrix_B, size_N, size_P);
	// print_matrix(matrix_C, size_M, size_P);
	printf("Execution time: %f seconds\n", finish - start);

	free_matrix(matrix_A);
	free_matrix(matrix_B);
	free_matrix(matrix_C);

	return 0;
}