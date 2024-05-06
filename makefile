all: question_1_1 question_1_1_pthreads

question_1_1: question_1_1.c
	gcc -Wall -o question_1_1 question_1_1.c

question_1_1_pthreads: question_1_1_pthreads.c
	gcc -Wall -o question_1_1_pthreads question_1_1_pthreads.c

pth_mat_vect_rand_split: pth_mat_vect_rand_split.c
	gcc -g -Wall -o pth_mat_vect_rand_split pth_mat_vect_rand_split.c -lpthread

clean:
	rm -rf pth_mat_vect_rand_split question_1_1