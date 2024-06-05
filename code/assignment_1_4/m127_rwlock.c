#include <stdio.h>
#include "m127_rwlock.h"

int m127_rwlock_init(m127_rwlock_t *m127_rwlock) {
	pthread_cond_init(&m127_rwlock->cond_var_readers, NULL);
	pthread_cond_init(&m127_rwlock->cond_var_writers, NULL);
	m127_rwlock->num_of_readers = 0;
	m127_rwlock->num_of_waiting_readers = 0;
	m127_rwlock->are_there_any_writers = 0;
	m127_rwlock->num_of_waiting_writers = 0;

	pthread_mutex_init(&m127_rwlock->m127_rwlock_mutex, NULL);

	return 0;
}

int m127_rwlock_destroy(m127_rwlock_t *m127_rwlock) {
	pthread_cond_destroy(&m127_rwlock->cond_var_readers);
	pthread_cond_destroy(&m127_rwlock->cond_var_writers);

	pthread_mutex_destroy(&m127_rwlock->m127_rwlock_mutex);

	return 0;
}

int m127_rwlock_rdlock(m127_rwlock_t *m127_rwlock, int my_rank) {
	pthread_mutex_lock(&m127_rwlock->m127_rwlock_mutex);

	while (m127_rwlock->are_there_any_writers) {
		m127_rwlock->num_of_waiting_readers++;
		pthread_cond_wait(&m127_rwlock->cond_var_readers, &m127_rwlock->m127_rwlock_mutex);
		m127_rwlock->num_of_waiting_readers--;
	}

	m127_rwlock->num_of_readers++;

	pthread_mutex_unlock(&m127_rwlock->m127_rwlock_mutex);

	return 0;
}

int m127_rwlock_wrlock(m127_rwlock_t *m127_rwlock, int my_rank) {
	pthread_mutex_lock(&m127_rwlock->m127_rwlock_mutex);

	while (m127_rwlock->are_there_any_writers || (m127_rwlock->num_of_readers > 0)) {
		m127_rwlock->num_of_waiting_writers++;
		pthread_cond_wait(&m127_rwlock->cond_var_writers, &m127_rwlock->m127_rwlock_mutex);
		m127_rwlock->num_of_waiting_writers--;
	}

	m127_rwlock->are_there_any_writers = 1;

	pthread_mutex_unlock(&m127_rwlock->m127_rwlock_mutex);
	return 0;
}

static int m127_rwlock_rdunlock(m127_rwlock_t *m127_rwlock, int my_rank) {

	m127_rwlock->num_of_readers--;

	if (m127_rwlock->num_of_readers == 0) {
		if (m127_rwlock->num_of_waiting_writers > 0) {
			pthread_cond_signal(&m127_rwlock->cond_var_writers);
		}
	}

	return 0;
}

static int m127_rwlock_wrunlock(m127_rwlock_t *m127_rwlock, int my_rank) {

	m127_rwlock->are_there_any_writers = 0;

#ifdef READERS_FIRST
	if (m127_rwlock->num_of_waiting_readers > 0) {
		pthread_cond_broadcast(&m127_rwlock->cond_var_readers);
	}
	else if (m127_rwlock->num_of_waiting_writers > 0) {
		pthread_cond_signal(&m127_rwlock->cond_var_writers);
	}
#else
	if (m127_rwlock->num_of_waiting_writers > 0) {
		pthread_cond_signal(&m127_rwlock->cond_var_writers);
	}
	else if (m127_rwlock->num_of_waiting_readers > 0) {
		pthread_cond_broadcast(&m127_rwlock->cond_var_readers);
	}

#endif

	return 0;
}

int m127_rwlock_unlock(m127_rwlock_t *m127_rwlock, int my_rank) {
	pthread_mutex_lock(&m127_rwlock->m127_rwlock_mutex);

	if (m127_rwlock->are_there_any_writers == 1) {
		m127_rwlock_wrunlock(m127_rwlock, my_rank);
	}
	else {
		m127_rwlock_rdunlock(m127_rwlock, my_rank);
	}

	pthread_mutex_unlock(&m127_rwlock->m127_rwlock_mutex);

	return 0;
}
