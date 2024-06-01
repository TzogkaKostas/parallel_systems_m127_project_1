all: sum_mutex sum_fatomic

sum_mutex: calculate_sum.c
	gcc -Wall calculate_sum.c -o sum_mutex -lpthread -DSUM_USING_MUTEXES

sum_fatomic: calculate_sum.c
	gcc -Wall calculate_sum.c -o sum_fatomic -lpthread -DSUM_USING_FATOMIC

clean:
	rm -rf *.o sum_mutex sum_fatomic