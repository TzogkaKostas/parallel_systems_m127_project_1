#include <stdio.h>
#include "m127_rwlock.h"



static pthread_mutex_t m127_rwlock_mutex;

void dump_struct(m127_rwlock_t *m127_rwlock, int flag) {
	PRINTF("\t%s: num_of_readers: %d\n", !flag ? "entry" : "exit", m127_rwlock->num_of_readers);
	PRINTF("\t%s: num_of_waiting_readers: %d\n", !flag ? "entry" : "exit", m127_rwlock->num_of_waiting_readers);
	PRINTF("\t%s: are_there_any_writers: %d\n", !flag ? "entry" : "exit", m127_rwlock->are_there_any_writers);
	PRINTF("\t%s: num_of_waiting_writers: %d\n", !flag ? "entry" : "exit", m127_rwlock->num_of_waiting_writers);
}

int m127_rwlock_init(m127_rwlock_t *m127_rwlock) {
	pthread_cond_init(&m127_rwlock->cond_var_readers, NULL);
	pthread_cond_init(&m127_rwlock->cond_var_writers, NULL);
	m127_rwlock->num_of_readers = 0;
	m127_rwlock->num_of_waiting_readers = 0;
	m127_rwlock->are_there_any_writers = 0;
	m127_rwlock->num_of_waiting_writers = 0;

	pthread_mutex_init(&m127_rwlock_mutex, NULL);

	return 0;
}

int m127_rwlock_destroy(m127_rwlock_t *m127_rwlock) {
	pthread_cond_destroy(&m127_rwlock->cond_var_readers);
	pthread_cond_destroy(&m127_rwlock->cond_var_writers);

	pthread_mutex_destroy(&m127_rwlock_mutex);

	return 0;
}

int m127_rwlock_rdlock(m127_rwlock_t *m127_rwlock, int my_rank) {
	pthread_mutex_lock(&m127_rwlock_mutex);

	PRINTF("m127_rwlock_rdlock entry %d\n", my_rank);
	dump_struct(m127_rwlock, 0);

	if (m127_rwlock->are_there_any_writers) {
		m127_rwlock->num_of_waiting_readers++;
		while(pthread_cond_wait(&m127_rwlock->cond_var_readers, 
				&m127_rwlock_mutex) != 0);
		m127_rwlock->num_of_waiting_readers--;
	}

	m127_rwlock->num_of_readers++;

	dump_struct(m127_rwlock, 1);
	PRINTF("m127_rwlock_rdlock exit %d\n", my_rank);

	pthread_mutex_unlock(&m127_rwlock_mutex);

	return 0;
}

int m127_rwlock_wrlock(m127_rwlock_t *m127_rwlock, int my_rank) {
	pthread_mutex_lock(&m127_rwlock_mutex);

	PRINTF("m127_rwlock_wrlock entry %d\n", my_rank);
	dump_struct(m127_rwlock, 0);

	m127_rwlock->num_of_waiting_writers++;

	if (m127_rwlock->are_there_any_writers || m127_rwlock->num_of_readers > 0) {
		while(pthread_cond_wait(&m127_rwlock->cond_var_writers, 
				&m127_rwlock_mutex) != 0);
	}

	m127_rwlock->num_of_waiting_writers--;

	m127_rwlock->are_there_any_writers = 1;

	dump_struct(m127_rwlock, 1);
	PRINTF("m127_rwlock_wrlock exit %d\n", my_rank);

	pthread_mutex_unlock(&m127_rwlock_mutex);


	return 0;
}

int m127_rwlock_rdunlock(m127_rwlock_t *m127_rwlock, int my_rank) {
	pthread_mutex_lock(&m127_rwlock_mutex);

	PRINTF("m127_rwlock_rdunlock entry %d\n", my_rank);
	dump_struct(m127_rwlock, 0);

	m127_rwlock->num_of_readers--;

	if (m127_rwlock->num_of_waiting_readers == 0) {
		if (m127_rwlock->num_of_waiting_writers > 0) {
			pthread_cond_signal(&m127_rwlock->cond_var_writers);
		}
	}

	dump_struct(m127_rwlock, 1);
	PRINTF("m127_rwlock_rdunlock exit %d\n", my_rank);

	pthread_mutex_unlock(&m127_rwlock_mutex);	

	return 0;
}

int m127_rwlock_wrunlock(m127_rwlock_t *m127_rwlock, int my_rank) {
	pthread_mutex_lock(&m127_rwlock_mutex);

	PRINTF("m127_rwlock_wrunlock entry %d\n", my_rank);
	dump_struct(m127_rwlock, 0);


	m127_rwlock->are_there_any_writers = 0;

#if 1
	if (m127_rwlock->num_of_waiting_readers > 0) {
		pthread_cond_broadcast(&m127_rwlock->cond_var_readers);
	}
	else if (m127_rwlock->num_of_waiting_writers > 0) {
		pthread_cond_signal(&m127_rwlock->cond_var_writers);
	}
#else
	if (m127_rwlock->num_of_waiting_writers > 0) {
		PRINTF("m127_rwlock_wrunlock signal writer %d\n", my_rank);
		pthread_cond_signal(&m127_rwlock->cond_var_writers);
	}
	else if (m127_rwlock->num_of_waiting_readers > 0) {
		PRINTF("m127_rwlock_wrunlock signal reader %d\n", my_rank);
		pthread_cond_broadcast(&m127_rwlock->cond_var_readers);
	}

#endif

	dump_struct(m127_rwlock, 1);
	PRINTF("m127_rwlock_wrunlock exit %d\n", my_rank);

	pthread_mutex_unlock(&m127_rwlock_mutex);

	return 0;
}