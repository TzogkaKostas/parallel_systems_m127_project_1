#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../common/timer.h"
#include "../common/matrix_functions.h"
#include <omp.h>
#include <math.h>


#define HELP_MESSAGE "Usage: %s -n <Array size> [-p <Use of Parallel algorithm> -t <Number of threads> -s <Min allowed array size for task creation>] \n"

int min_allowed_arr_size = 0;

int parse_arguments(int argc, char* argv[], int *_size, 
					int *_use_parallel_algorithm, int *_num_of_threads, 
					int *_min_allowed_arr_size) {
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
		else if (strcmp(argv[i], "-s") == 0) {
			*_min_allowed_arr_size = atoi(argv[i+1]);
		}
	}

	if (*_size <= 0 || (*_use_parallel_algorithm && *_num_of_threads <= 0) || _min_allowed_arr_size < 0 ) {
		printf(HELP_MESSAGE, argv[0]);
		return 2;
	}

	printf("Array size:%d\nNumber of Threads:%d\nAlgorithm:%s\n", 
			*_size, *_num_of_threads, *_use_parallel_algorithm  ? "Parallel" : "Serial");

	return 0;
}

int sort_validation(double *array, int array_size) {
	int i;

	for (i=0; i < array_size - 1; i++) {
		if (array[i] > array[i + 1])
			return 0;
	}

	return 1;
}

void copy_array(double *dest, double *source, int from, int to) {
	for (int i=0; i < to; i++)
		dest[i] = source[i + from];
}

void merge(double *array, int left, int mid, int right) {
	int size_left, size_right;
	size_left = mid - left + 1;
	size_right = right - mid;

	double *array_left;
	double *array_right;
	initialize_vector(&array_left, size_left);
	initialize_vector(&array_right, size_right);

	copy_array(array_left, array, left, size_left);
	copy_array(array_right, array, mid + 1, size_right);

	int i, j, k;
	for (i=0, j=0, k=left; i < size_left && j < size_right; k++) {
		if (array_left[i] < array_right[j]) {
			array[k] = array_left[i];
			i++;
		}
		else {
			array[k] = array_right[j];
			j++;
		}
	}

	for (; i < size_left; i++, k++) {
		array[k] = array_left[i];
	}

	for (; j < size_right; j++, k++) {
		array[k] = array_right[j];
	}

	free_vector(array_left);
	free_vector(array_right);
}

void merge_sort(double *array, int left, int right) {
	if (left >= right) 
		return;

	int mid = left + (right - left)/2;

	merge_sort(array, left, mid);
	merge_sort(array, mid + 1, right);

	merge(array, left, mid, right);
}


void merge_sort_omp(double *array, int left, int right) {
	if (left >= right)
		return;

	int mid = left + (right - left) / 2;

	#pragma omp task shared(array) firstprivate(left, mid) if(right - left > min_allowed_arr_size)
	merge_sort_omp(array, left, mid);

	#pragma omp task shared(array) firstprivate(mid, right) if(right - left > min_allowed_arr_size)
	merge_sort_omp(array, mid + 1, right);

	#pragma omp taskwait
	merge(array, left, mid, right);

}



int main(int argc, char* argv[]) {
	double start, finish;
	int array_size;
    int use_parallel_algorithm = 0;
	int num_of_threads = 0;

	if (parse_arguments(argc, argv, &array_size, &use_parallel_algorithm,
                            &num_of_threads, &min_allowed_arr_size) != 0)
		return 1;

	double *array = NULL;
	initialize_vector(&array, array_size);
	generate_vector_rounded(array, array_size, 10000);

	#ifdef DEBUG
	print_row_vector(array, array_size);
	#endif

	GET_TIME(start);
    if (use_parallel_algorithm) {
		#pragma omp parallel num_threads(num_of_threads) shared(array, array_size, min_allowed_arr_size)
		{
			#pragma omp single
			{
				merge_sort_omp(array, 0, array_size - 1);
			}
		}
    }
    else {
		merge_sort(array, 0, array_size - 1);
		
    }
	GET_TIME(finish);

	#ifdef DEBUG
	print_row_vector(array, array_size);
	#endif

	if (!sort_validation(array, array_size)) {
		printf("Warning: Array hasn't been sorted\n");
		return 1;
	}

	printf("Execution time:%f seconds\n", finish - start);

	return 0;
}