#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#ifdef MONTE_CARLO_PI_PTHREADS
#include <pthread.h>
#endif
#ifdef MONTE_CARLO_PI_OMP
#include <omp.h>
#endif
#include "my_rand.h"

#ifdef MONTE_CARLO_PI
	#define HELP_MESSAGE "Usage: ./"__FILE__" -n <number of points>\n"
#else
	#define HELP_MESSAGE "Usage: ./"__FILE__" -n <number of points> -p <number of threads>\n"
#endif


int 			g_num_of_threads = 0;
long long int 	g_num_of_points = 0;
#if defined(MONTE_CARLO_PI_PTHREADS) || defined(MONTE_CARLO_PI_OMP)
long long int 	g_circle_points = 0;
long long int 	g_points_per_thread = 0;
#endif
#ifdef MONTE_CARLO_PI_PTHREADS
pthread_mutex_t g_counter_mutex;
#endif


int parse_arguments(int argc, char* argv[], long long int *num_of_points, int *num_of_threads) {
   for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
			printf(HELP_MESSAGE);
			return 1;
		} 
		else if (strcmp(argv[i], "-n") == 0) {
			*num_of_points = strtoll(argv[i+1], NULL, 10);
		}
		#ifndef MONTE_CARLO_PI
		else if (strcmp(argv[i], "-p") == 0) {
			*num_of_threads = atoi(argv[i+1]);
		}
		#endif
	}

	if (*num_of_points <= 0) {
		printf(HELP_MESSAGE);
		return 2;
	}
	printf("Number of Points: %lld\n", *num_of_points);

	#ifndef MONTE_CARLO_PI
	if (*num_of_threads <= 0) {
		printf(HELP_MESSAGE);
		return 3;
	}
	printf("Number of Threads: %d\n", *num_of_threads);
	#endif

	return 0;
}

/**
 * @brief Get a random number between -1 and 1
 * 
 * @return double 
 */
double get_random_number() {
	return (rand()/((double)RAND_MAX))*2 - 1;;
}

double get_square_distance(double point_x, double point_y) {
	return point_x*point_x + point_y*point_y;
}

long long int monte_carlo_circle_points(long long int start_row, long long int end_row) {
	double x, y;
	long long int circle_points, point;

	circle_points = 0;
	for (point = start_row; point < end_row; point++) {
		x = get_random_number();
		y = get_random_number();
		if (get_square_distance(x, y) <= 1) 
			circle_points++;
	}

	return circle_points;
}

#ifdef MONTE_CARLO_PI_PTHREADS
void* _monte_carlo_circle_points_pthreads(void *data) {
	long long int my_circle_points, my_start_row, my_end_row;
	int my_rank = (long)data;

	my_start_row = my_rank*g_points_per_thread;
	my_end_row = my_start_row + g_points_per_thread;

	my_circle_points = monte_carlo_circle_points(my_start_row, my_end_row);

	pthread_mutex_lock(&g_counter_mutex);
	g_circle_points += my_circle_points;
	pthread_mutex_unlock(&g_counter_mutex);
	return NULL;
}

long long int monte_carlo_circle_points_pthreads () {
	pthread_t* thread_handles;

	g_points_per_thread = g_num_of_points/(double)g_num_of_threads;
	thread_handles = malloc(g_num_of_threads*sizeof(pthread_t));
	pthread_mutex_init(&g_counter_mutex, NULL);

	for (long thread = 0; thread < g_num_of_threads; thread++) {
		pthread_create(&thread_handles[thread], NULL, 
				_monte_carlo_circle_points_pthreads, (void*) thread);
	}

	for (long thread = 0; thread < g_num_of_threads; thread++) {
		pthread_join(thread_handles[thread], NULL);
	}

	pthread_mutex_destroy(&g_counter_mutex);

	return g_circle_points;
}
#endif

#ifdef MONTE_CARLO_PI_OMP
void* _monte_carlo_circle_points_omp(void *data) {
	long long int my_circle_points, my_start_row, my_end_row;
	int my_rank = (long)data;

	my_start_row = my_rank*g_points_per_thread;
	my_end_row = my_start_row + g_points_per_thread;

	my_circle_points = monte_carlo_circle_points(my_start_row, my_end_row);

	g_circle_points += my_circle_points;

	return NULL;
}

long long int monte_carlo_circle_points_omp() {

	g_points_per_thread = g_num_of_points/(double)g_num_of_threads;

	# pragma omp parallel reduction (+: g_circle_points) num_threads(g_num_of_threads) 
	{
		_monte_carlo_circle_points_omp((void*)(long)omp_get_thread_num());
	}

	return g_circle_points;
}
#endif


int main(int argc, char* argv[]) {
	double estimated_pi;
	long long int circle_points = 0;
	struct timespec start, end;
	double elapsed;

	if (parse_arguments(argc, argv, &g_num_of_points, &g_num_of_threads) != 0)
		return 1;

	clock_gettime(CLOCK_MONOTONIC, &start);

	#ifdef MONTE_CARLO_PI
		circle_points = monte_carlo_circle_points(0, g_num_of_points);
	#elif MONTE_CARLO_PI_PTHREADS
		circle_points = monte_carlo_circle_points_pthreads();
	#elif MONTE_CARLO_PI_OMP
		circle_points = monte_carlo_circle_points_omp();
	#endif

	clock_gettime(CLOCK_MONOTONIC, &end);

	estimated_pi = 4*circle_points/((double) g_num_of_points);

	printf("Estimated PI: %f\n", estimated_pi);
	elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Execution time: %f seconds\n", elapsed);

	return 0;
}