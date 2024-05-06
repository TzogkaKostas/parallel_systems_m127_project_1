#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define HELP_MESSAGE "Usage: ./question_1_1 -n <number of points>\n"

int parse_arguments(int argc, char* argv[], long long int *num_of_points) {
   for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
			printf(HELP_MESSAGE);
			return 1;
		} 
		else if (strcmp(argv[i], "-n") == 0) {
			*num_of_points = strtoll(argv[i+1], NULL, 10);
		}
	}

	if (*num_of_points <= 0) {
		printf(HELP_MESSAGE);
		return 2;
	}

	printf("Number of Points: %lld\n", *num_of_points);

	return 0;
}

double get_random_number(double from, double to) {
	return (rand()/((double)RAND_MAX))*2 - 1;
}

double get_square_distance(double point_x, double point_y) {
	return point_x*point_x + point_y*point_y;
}

long long int monte_carlo_circle_points(long long int num_of_points) {
	long long int circle_points, point;
	double x, y;

	srand(time(NULL));

	circle_points = 0;
	for (point = 0; point < num_of_points; point++) {
		x = get_random_number(-1, 1);
		y = get_random_number(-1, 1);
		if (get_square_distance(x, y) <= 1) 
			circle_points++;
	}

	return circle_points;
}

int main(int argc, char* argv[]) {
	long long int num_of_points = 0;
	double estimated_pi;
	long long int circle_points;

	if (parse_arguments(argc, argv, &num_of_points) != 0)
		return 1;

	circle_points = monte_carlo_circle_points(num_of_points);

	estimated_pi = 4*circle_points/((double) num_of_points);

	printf("Estimated PI: %f\n", estimated_pi);

	return 0;
}