#include <pthread.h>

typedef struct m127_rwlock_t {
	pthread_cond_t cond_var_writers;
	pthread_cond_t cond_var_readers;
	int num_of_readers;
	int num_of_waiting_readers;
	int are_there_any_writers;
	int num_of_waiting_writers;
} m127_rwlock_t;

int m127_rwlock_init(m127_rwlock_t *m127_rwlock);
int m127_rwlock_destroy(m127_rwlock_t *m127_rwlock);
int m127_rwlock_rdlock(m127_rwlock_t *m127_rwlock, int my_rank);
int m127_rwlock_wrlock(m127_rwlock_t *m127_rwlock, int my_rank);
int m127_rwlock_rdunlock(m127_rwlock_t *m127_rwlock, int my_rank);
int m127_rwlock_wrunlock(m127_rwlock_t *m127_rwlock, int my_rank);


#if 0
    #define PRINTF(...) printf(__VA_ARGS__)
    #define DUMP_STRUCT(...) dump_struct(__VA_ARGS__)

#else
    #define PRINTF(...)
    #define DUMP_STRUCT(...) 
#endif