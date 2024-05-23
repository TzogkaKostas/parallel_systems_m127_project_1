all: pth_ll_rwl

pth_ll_rwl.o: pth_ll_rwl.c
	gcc -Wall -c pth_ll_rwl.c -o pth_ll_rwl.o

pth_ll_rwl: pth_ll_rwl.o my_rand.o
	gcc -Wall pth_ll_rwl.o my_rand.o -o pth_ll_rwl -lpthread

my_rand.o: ../common/my_rand.c
	gcc -c ../common/my_rand.c

clean:
	rm -rf *.o pth_ll_rwl