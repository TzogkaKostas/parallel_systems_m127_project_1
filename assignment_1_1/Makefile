all: monte_carlo_pi monte_carlo_pi_pthreads monte_carlo_pi_omp

monte_carlo_pi.o: monte_carlo_pi.c ../common/timer.h
	gcc -Wall -c monte_carlo_pi.c -DMONTE_CARLO_PI

monte_carlo_pi: monte_carlo_pi.o my_rand.o
	gcc -Wall monte_carlo_pi.o my_rand.o -o monte_carlo_pi 

# PThreads
monte_carlo_pi_pthreads.o: monte_carlo_pi.c ../common/timer.h
	gcc -Wall -c monte_carlo_pi.c -o monte_carlo_pi_pthreads.o -DMONTE_CARLO_PI_PTHREADS

monte_carlo_pi_pthreads: monte_carlo_pi_pthreads.o my_rand.o
	gcc -Wall monte_carlo_pi_pthreads.o my_rand.o -o monte_carlo_pi_pthreads -lpthread

# OpenMP
monte_carlo_pi_omp.o: monte_carlo_pi.c ../common/timer.h
	gcc -Wall -fopenmp -c monte_carlo_pi.c -o monte_carlo_pi_omp.o -DMONTE_CARLO_PI_OMP

monte_carlo_pi_omp: monte_carlo_pi_omp.o my_rand.o
	gcc -Wall -fopenmp monte_carlo_pi_omp.o my_rand.o -o monte_carlo_pi_omp

# my_rand
my_rand.o: ../common/my_rand.c
	gcc -c ../common/my_rand.c

clean:
	rm -rf *.o monte_carlo_pi monte_carlo_pi_pthreads monte_carlo_pi_omp