#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../common/timer.h"
#include "../common/matrix_functions.h"


#define HELP_MESSAGE "Usage: %s -n <Linear System size> [-p <Use of Parallel algorithm> -t <Number of threads>]\n"


int parse_arguments(int argc, char* argv[], int *_size, 
						int *_use_parallel_algorithm, int *_num_of_threads) {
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

	if (*_size <= 0 || (*_use_parallel_algorithm && *_num_of_threads <= 0) ) {
		printf(HELP_MESSAGE, argv[0]);
		return 2;
	}

	printf("Linear System size:%d\nNumber of Threads:%d\nAlgorithm:%s\n", 
			*_size, *_num_of_threads, 
			*_use_parallel_algorithm  ? "Parallel" : "Serial");

	return 0;
}

void gauss_elimination(double *matrix_A, double *vector_x , double *vector_b, 
						int size) {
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

void back_substitution(double *matrix_A, double *vector_x, double *vector_b,
						int size) {
	int row, col;

	for (row = size - 1; row >= 0; row--) {
		vector_x[row] = vector_b[row];

		for (col = row+1; col < size; col++) {
			vector_x[row] -= matrix_A[row*size + col]*vector_x[col];
		}

		vector_x[row] /= matrix_A[row*size + row];
	}
}

void gauss_elimination_omp(double *matrix_A, double *vector_x, double *vector_b,
							int size, int num_of_threads) {
	int i, j, k;
	double ratio;

 	#pragma omp parallel num_threads(num_of_threads) default(none) \
			private(i, j, k, ratio) shared(matrix_A, vector_x, vector_b, size)
	for (i = 0; i < size - 1; i++) {
		#pragma omp for schedule(static, 1)
		for (j = i + 1; j < size; j++) {
			ratio = matrix_A[j*size + i]/matrix_A[i*size + i];
			for (k = i; k < size; k++)
				matrix_A[j*size + k] -= (ratio*matrix_A[i*size + k]);
			vector_b[j] -= (ratio*vector_b[i]);
		}
	}
}

void back_substitution_omp(double *matrix_A, double *vector_x, double *vector_b, 
							int size, int num_of_threads) {
	int row, col;
	double sum;

 	#pragma omp parallel num_threads(num_of_threads) default(none) \
			private(row, col) shared(matrix_A, vector_x, vector_b, size, sum)
	for (row = size - 1; row >= 0; row--) {
		#pragma omp single
		sum = 0.0;

		#pragma omp for reduction(-: sum)
		for (col = row + 1; col < size; col++)
			sum += matrix_A[row*size + col]*vector_x[col];

		#pragma omp single
		vector_x[row] = (vector_b[row] - sum)/matrix_A[row*size + row];
	}
}


int main(int argc, char* argv[]) {
	double start, finish, gauss_elapsed, sub_elapsed;
	double *matrix_A = NULL, *vector_x = NULL, *vector_b = NULL;
    int size = 0;
    int use_parallel_algorithm = 0;
    int num_of_threads = 0;

	if (parse_arguments(argc, argv, &size, &use_parallel_algorithm,
                            &num_of_threads) != 0)
		return 1;

	initialize_matrix(&matrix_A, size, size);
	initialize_vector(&vector_x, size);
	initialize_vector(&vector_b, size);

	generate_matrix_rounded_non_zero(matrix_A, size, size, 100);
	generate_vector_rounded(vector_b, size, 10);

	#ifdef DEBUG
	print_matrix(matrix_A, size, size);
	print_column_vector(vector_x, size);
	print_column_vector(vector_b, size);
	#endif

    if (use_parallel_algorithm) {
		GET_TIME(start);
		gauss_elimination_omp(matrix_A, vector_x, vector_b, size, num_of_threads);
		GET_TIME(finish);
		gauss_elapsed = finish - start;

		GET_TIME(start);
		back_substitution_omp(matrix_A, vector_x, vector_b, size, num_of_threads);    
		GET_TIME(finish);
		sub_elapsed = finish - start;
	}
    else {
		GET_TIME(start);
		gauss_elimination(matrix_A, vector_x, vector_b, size);
		GET_TIME(finish);
		gauss_elapsed = finish - start;

		GET_TIME(start);
		back_substitution(matrix_A, vector_x, vector_b, size);    
		GET_TIME(finish);
		sub_elapsed = finish - start;
	}

	#ifdef DEBUG
	print_matrix(matrix_A, size, size);
	print_column_vector(vector_x, size);
	print_column_vector(vector_b, size);
	#endif
	printf("Gauss elimination elapsed time:%f seconds\n", gauss_elapsed);
	printf("Back substitution elapsed time:%f seconds\n", sub_elapsed);

	return 0;
}