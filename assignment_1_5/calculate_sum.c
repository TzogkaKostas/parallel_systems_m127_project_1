#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../common/timer.h"
#include <pthread.h>
#ifdef SUM_USING_FATOMIC
#include <stdatomic.h>
#endif

#define HELP_MESSAGE "Usage: %s -i <iterations> -p <number of threads>\n"


int num_of_threads;
int total_iterations;
int iters_per_thread;

#ifdef SUM_USING_MUTEXES
pthread_mutex_t sum_mutex;
long long int total_sum;
#else
atomic_llong total_sum;
#endif

int parse_arguments(int argc, char* argv[], int *_total_iterations, int *_num_of_threads) {
   for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
			printf(HELP_MESSAGE, argv[0]);
			return 1;
		} 
		else if (strcmp(argv[i], "-i") == 0) {
			*_total_iterations = atoi(argv[i+1]);
		}
		#ifndef MONTE_CARLO_PI
		else if (strcmp(argv[i], "-p") == 0) {
			*_num_of_threads = atoi(argv[i+1]);
		}
		#endif
	}

	if (*_total_iterations <= 0 || *_num_of_threads <= 0) {
		printf(HELP_MESSAGE, argv[0]);
		return 2;
	}

	printf("Number of Points: %d, Number of Threads: %d\n", 
			*_total_iterations, *_num_of_threads);

	return 0;
}

long long int calculate_sum(void *(*calculation_function)(void *data)) {
	pthread_t *thread_handles;

	iters_per_thread = total_iterations/num_of_threads;
	thread_handles = malloc(num_of_threads*sizeof(pthread_t));

#ifdef SUM_USING_MUTEXES
	pthread_mutex_init(&sum_mutex, NULL);
	total_sum = 0;
#else
	total_sum = ATOMIC_VAR_INIT(0);;
#endif

	for (long thread = 0; thread < num_of_threads; thread++) {
		pthread_create(&thread_handles[thread], NULL, calculation_function, (void*) thread);
	}

	for (long thread = 0; thread < num_of_threads; thread++) {
		pthread_join(thread_handles[thread], NULL);
	}

#ifdef SUM_USING_MUTEXES
	pthread_mutex_destroy(&sum_mutex);
#endif

#ifdef SUM_USING_MUTEXES
	return total_sum;
#else
	return atomic_load(&total_sum);
#endif


}

#ifdef SUM_USING_MUTEXES
void* calculate_sum_using_mutexes(void *data) {

	for (int i=0; i < iters_per_thread; i++) {
		pthread_mutex_lock(&sum_mutex);
		total_sum++;
		pthread_mutex_unlock(&sum_mutex);
	}

	return NULL;
}
#else
void* calculate_sum_using_fatomic(void *data) {

	for (int i=0; i < iters_per_thread; i++) {
		atomic_fetch_add(&total_sum, 1);
	}

	return NULL;
}
#endif

int main(int argc, char* argv[]) {
	long long int sum = 0;
	double start, finish;

	if (parse_arguments(argc, argv, &total_iterations, &num_of_threads) != 0)
		return 1;

	GET_TIME(start);

	#ifdef SUM_USING_MUTEXES
		sum = calculate_sum(calculate_sum_using_mutexes);
	#else
		sum = calculate_sum(calculate_sum_using_fatomic);
	#endif

	GET_TIME(finish);

	#ifdef SUM_USING_MUTEXES
		printf("Sum using mutexes: %lld\n", sum);
	#else
		printf("Sum using fatomic: %lld\n", sum);
	#endif
	printf("Execution time: %f seconds\n", finish - start);

	return 0;
}