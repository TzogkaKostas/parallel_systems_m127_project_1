#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../common/timer.h"
#include "../common/matrix_functions.h"
#include <pthread.h>


#define HELP_MESSAGE "Usage: %s -n <Linear System size> -t <number of threads> [-p <Use of Parallel algorithm>]\n"


int parse_arguments(int argc, char* argv[], int *_size, int *_num_of_threads, int *_use_parallel_algorithm) {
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

	if (*_size <= 0 || *_num_of_threads <= 0) {
		printf(HELP_MESSAGE, argv[0]);
		return 2;
	}

	printf("Linear System size:%d\nNumber of Threads:%d\nAlgorithm:%s\n", 
			*_size, *_num_of_threads, *_use_parallel_algorithm  ? "Parallel" : "Serial");

	return 0;
}

int main(int argc, char* argv[]) {
	double start, finish;
	double *matrix_A = NULL, *vector_x = NULL, *vector_b = NULL;
    int linear_system_size = 0;
    int use_parallel_algorithm = 0;
    int num_of_threads = 0;

	if (parse_arguments(argc, argv, &linear_system_size, &num_of_threads,
                            &use_parallel_algorithm) != 0)
		return 1;

	initialize_matrix(&matrix_A, linear_system_size, linear_system_size);
	initialize_vector(&vector_x, linear_system_size);
	initialize_vector(&vector_b, linear_system_size);

	generate_matrix(matrix_A, linear_system_size, linear_system_size);
	generate_vector(vector_b, linear_system_size);

	GET_TIME(start);
    if (use_parallel_algorithm) {
        sleep(1);
    }
    else {
        sleep(2);
    }
	GET_TIME(finish);

	print_matrix(matrix_A, linear_system_size, linear_system_size);
	print_column_vector(vector_x, linear_system_size);
	print_column_vector(vector_b, linear_system_size);
	printf("Execution time:%f seconds\n", finish - start);

	return 0;
}