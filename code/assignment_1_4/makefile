all: pth_ll_rwl_readers pth_ll_rwl_writers pth_ll_rwl_base


pth_ll_rwl.o: pth_ll_rwl.c m127_rwlock.h
	gcc -Wall -c pth_ll_rwl.c -o pth_ll_rwl.o ${CFLAGS}

# Readers first
m127_rwlock_readers.o: m127_rwlock.c m127_rwlock.h
	gcc -Wall -c m127_rwlock.c -o m127_rwlock_readers.o -DREADERS_FIRST

pth_ll_rwl_readers: pth_ll_rwl.o my_rand.o m127_rwlock_readers.o m127_rwlock.h
	gcc -Wall -g pth_ll_rwl.o my_rand.o m127_rwlock_readers.o -o pth_ll_rwl_readers -lpthread 


# Writers first  
m127_rwlock_writers.o: m127_rwlock.c m127_rwlock.h
	gcc -Wall -c m127_rwlock.c -o m127_rwlock_writers.o -DWRITERS_FIRST

pth_ll_rwl_writers: pth_ll_rwl.o my_rand.o m127_rwlock_writers.o m127_rwlock.h
	gcc -Wall -g pth_ll_rwl.o my_rand.o m127_rwlock_writers.o -o pth_ll_rwl_writers -lpthread 



# Base program using pthread's rwlocks
pth_ll_rwl_base.o: pth_ll_rwl_base.c
	gcc -Wall -c pth_ll_rwl_base.c -o pth_ll_rwl_base.o ${CFLAGS}

pth_ll_rwl_base: pth_ll_rwl_base.o my_rand.o
	gcc -Wall pth_ll_rwl_base.o my_rand.o -o pth_ll_rwl_base -lpthread

my_rand.o: ../common/my_rand.c
	gcc -c ../common/my_rand.c

clean:
	rm -rf *.o pth_ll_rwl_readers pth_ll_rwl_writers pth_ll_rwl_base