/* File:     pth_ll_rwl.c
 *
 * Purpose:  Implement a multi-threaded sorted linked list of 
 *           ints with ops insert, print, member, delete, free list.  
 *           This version uses read-write locks
 * 
 * Compile:  gcc -g -Wall -o pth_ll_rwl pth_ll_rwl.c 
 *              my_rand.c -lpthread
 *           needs timer.h and my_rand.h
 * Usage:    ./pth_ll_rwl <thread_count>
 * Input:    total number of keys inserted by main thread
 *           total number of ops of each type carried out by each
 *              thread.
 * Output:   Elapsed time to carry out the ops
 *
 * Notes:
 *    1.  Repeated values are not allowed in the list
 *    2.  DEBUG compile flag used.  To get debug output compile with
 *        -DDEBUG command line flag.
 *    3.  Uses the Unix 98 Standard implementation of read-write locks.
 *    4.  The random function is not threadsafe.  So this program
 *        uses a simple linear congruential generator.
 *    5.  -DOUTPUT flag to gcc will show list before and after
 *        threads have worked on it.
 *
 * IPP:   Section 4.9.3 (pp. 187 and ff.)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "../common/my_rand.h"
#include "../common/timer.h"
#include "m127_rwlock.h"

#define HELP_MESSAGE "Usage: %s -p <num of threads> -k <num of keys> " \
			" -o <num of ops> -s <search percentage> -i <insert percentage>\n"

/* Random ints are less than MAX_KEY */
const int MAX_KEY = 100;


/* Struct for list nodes */
struct list_node_s {
   int    data;
   struct list_node_s* next;
};

/* Shared variables */
struct      list_node_s* head = NULL;  
int         thread_count = 0;
int         total_ops = 0;
double      insert_percent = 0.0;
double      search_percent = 0.0;
double      delete_percent = 0.0;
pthread_rwlock_t     rwlock;
pthread_mutex_t      count_mutex;
int         member_count = 0, insert_count = 0, delete_count = 0;

m127_rwlock_t        m127_rwlock;

/* Setup and cleanup */
void        Usage(char* prog_name);
void        Get_input(int* inserts_in_main_p);
int parse_arguments(int argc, char* argv[], int *inserts_in_main_p, 
					 int *num_of_threads);

/* Thread function */
void*       Thread_work(void* rank);

/* List operations */
int         Insert(int value);
void        Print(void);
int         Member(int value);
int         Delete(int value);
void        Free_list(void);
int         Is_empty(void);

/*-----------------------------------------------------------------*/
int main(int argc, char* argv[]) {
   long i; 
   int key, success, attempts;
   pthread_t* thread_handles;
   int inserts_in_main;
   unsigned seed = 1;
   double start, finish;

	if (parse_arguments(argc, argv, &inserts_in_main, &thread_count) != 0)
		return 1;

   /* Try to insert inserts_in_main keys, but give up after */
   /* 2*inserts_in_main attempts.                           */
   i = attempts = 0;
   while ( i < inserts_in_main && attempts < 2*inserts_in_main ) {
	//   key = my_rand(&seed) % MAX_KEY;
	  success = Insert(i);
     printf("Inserted %d key in the list %d\n", i, success);
	  attempts++;
	  if (success) i++;
   }
   printf("Inserted %ld keys in empty list\n", i);

#  ifdef OUTPUT
   printf("Before starting threads, list = \n");
   Print();
   printf("\n");
#  endif

   thread_handles = malloc(thread_count*sizeof(pthread_t));
   pthread_mutex_init(&count_mutex, NULL);
   m127_rwlock_init(&m127_rwlock);

   GET_TIME(start);
   for (i = 0; i < thread_count; i++)
	  pthread_create(&thread_handles[i], NULL, Thread_work, (void*) i);

   for (i = 0; i < thread_count; i++)
	  pthread_join(thread_handles[i], NULL);
   GET_TIME(finish);
   printf("Elapsed time = %e seconds\n", finish - start);
   printf("Total ops = %d\n", total_ops);
   printf("member ops = %d\n", member_count);
   printf("insert ops = %d\n", insert_count);
   printf("delete ops = %d\n", delete_count);

#  ifdef OUTPUT
   printf("After threads terminate, list = \n");
   Print();
   printf("\n");
#  endif

   Free_list();
   m127_rwlock_destroy(&m127_rwlock);
   pthread_mutex_destroy(&count_mutex);
   free(thread_handles);

   return 0;
}  /* main */


/*-----------------------------------------------------------------*/
void* Thread_work(void* rank) {
   long my_rank = (long) rank;
   int i, val;
   double which_op;
   unsigned seed = my_rank + 1;
   int my_member_count = 0, my_insert_count=0, my_delete_count=0;
   int ops_per_thread = total_ops/thread_count;

   for (i = 0; i < ops_per_thread; i++) {
	  which_op = my_drand(&seed);
	//   val = my_rand(&seed) % MAX_KEY;
     val = i;
   //   printf("val: %lf %ld\n", which_op, my_rank);
	  if (which_op < search_percent) {
       PRINTF("\t\t\t\t\tMember: %ld\n", my_rank);
		 m127_rwlock_rdlock(&m127_rwlock, my_rank);
		 Member(val);
		 m127_rwlock_rdunlock(&m127_rwlock, my_rank);
       PRINTF("\t\t\t\t\tMember: %ld done\n", my_rank);
		 my_member_count++;
	  } else if (which_op < search_percent + insert_percent) {
       PRINTF("\t\t\t\t\tInsert: %ld\n", my_rank);
		 m127_rwlock_wrlock(&m127_rwlock, my_rank);
		 Insert(val);
		 m127_rwlock_wrunlock(&m127_rwlock, my_rank);
       PRINTF("\t\t\t\t\tInsert: %ld done\n", my_rank);
		 my_insert_count++;
	  } else { /* delete */
       PRINTF("\t\t\t\t\tDelete: %ld\n", my_rank);
		 m127_rwlock_wrlock(&m127_rwlock, my_rank);
		 Delete(val);
		 m127_rwlock_wrunlock(&m127_rwlock, my_rank);
       PRINTF("\t\t\t\t\tDelete: %ld done\n", my_rank);
		 my_delete_count++;
	  }
   }  /* for */

   pthread_mutex_lock(&count_mutex);
   member_count += my_member_count;
   insert_count += my_insert_count;
   delete_count += my_delete_count;
   pthread_mutex_unlock(&count_mutex);

   PRINTF("\t\t\t\t\t\t\tdone: %ld\n", my_rank);
   return NULL;
}  /* Thread_work */

/*-----------------------------------------------------------------*/
void Usage(char* prog_name) {
   fprintf(stderr, HELP_MESSAGE, prog_name);
   exit(0);
}  /* Usage */

/*-----------------------------------------------------------------*/
void Get_input(int* inserts_in_main_p) {

   printf("How many keys should be inserted in the main thread?\n");
   scanf("%d", inserts_in_main_p);
   printf("How many ops total should be executed?\n");
   scanf("%d", &total_ops);
   printf("Percent of ops that should be searches? (between 0 and 1)\n");
   scanf("%lf", &search_percent);
   printf("Percent of ops that should be inserts? (between 0 and 1)\n");
   scanf("%lf", &insert_percent);
   delete_percent = 1.0 - (search_percent + insert_percent);
}  /* Get_input */

int parse_arguments(int argc, char* argv[], int *inserts_in_main_p, 
					 int *num_of_threads) {
   for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
			printf(HELP_MESSAGE, argv[0]);
			return 1;
		} 
		else if (strcmp(argv[i], "-k") == 0) {
			*inserts_in_main_p = atoi(argv[i+1]);
		}
		else if (strcmp(argv[i], "-o") == 0) {
			total_ops = atoi(argv[i+1]);
		}
	  else if (strcmp(argv[i], "-s") == 0) {
			search_percent = strtod(argv[i+1], NULL);
		}
	  else if (strcmp(argv[i], "-i") == 0) {
			insert_percent = strtod(argv[i+1], NULL);
		}
		else if (strcmp(argv[i], "-p") == 0) {
			*num_of_threads = atoi(argv[i+1]);
		}
	}

   	delete_percent = 1.0 - (search_percent + insert_percent);

	if (*inserts_in_main_p < 0 || total_ops < 0 || search_percent < 0.0 ||
		 insert_percent < 0.0 || delete_percent < 0.0 || *num_of_threads <= 0) {
		printf(HELP_MESSAGE, argv[0]);
		return 2;
	}

	printf("num_of_threads: %d, inserts_in_main_p: %d, total_ops: %d, "
			"search_percent: %lf, insert_percent: %lf, delete_percent:%lf \n", 
		 	*num_of_threads, *inserts_in_main_p, total_ops, search_percent, 
			insert_percent, delete_percent);

	return 0;
}

/*-----------------------------------------------------------------*/
/* Insert value in correct numerical location into list */
/* If value is not in list, return 1, else return 0 */
int Insert(int value) {
   struct list_node_s* curr = head;
   struct list_node_s* pred = NULL;
   struct list_node_s* temp;
   int rv = 1;
   
   while (curr != NULL && curr->data < value) {
	  pred = curr;
	  curr = curr->next;
   }

   if (curr == NULL || curr->data > value) {
	  temp = malloc(sizeof(struct list_node_s));
	  temp->data = value;
	  temp->next = curr;
	  if (pred == NULL)
		 head = temp;
	  else
		 pred->next = temp;
   } else { /* value in list */
	  rv = 0;
   }

   return rv;
}  /* Insert */

/*-----------------------------------------------------------------*/
void Print(void) {
   struct list_node_s* temp;

   printf("list = ");

   temp = head;
   while (temp != (struct list_node_s*) NULL) {
	  printf("%d ", temp->data);
	  temp = temp->next;
   }
   printf("\n");
}  /* Print */


/*-----------------------------------------------------------------*/
int  Member(int value) {
   struct list_node_s* temp;

   temp = head;
   while (temp != NULL && temp->data < value)
	  temp = temp->next;

   if (temp == NULL || temp->data > value) {
#     ifdef DEBUG
	  printf("%d is not in the list\n", value);
#     endif
	  return 0;
   } else {
#     ifdef DEBUG
	  printf("%d is in the list\n", value);
#     endif
	  return 1;
   }
}  /* Member */

/*-----------------------------------------------------------------*/
/* Deletes value from list */
/* If value is in list, return 1, else return 0 */
int Delete(int value) {
   struct list_node_s* curr = head;
   struct list_node_s* pred = NULL;
   int rv = 1;

   /* Find value */
   while (curr != NULL && curr->data < value) {
	  pred = curr;
	  curr = curr->next;
   }
   
   if (curr != NULL && curr->data == value) {
	  if (pred == NULL) { /* first element in list */
		 head = curr->next;
#        ifdef DEBUG
		//  printf("Freeing %d\n", value);
#        endif
		 free(curr);
	  } else { 
		 pred->next = curr->next;
#        ifdef DEBUG
		//  printf("Freeing %d\n", value);
#        endif
		 free(curr);
	  }
   } else { /* Not in list */
	  rv = 0;
   }

   return rv;
}  /* Delete */

/*-----------------------------------------------------------------*/
void Free_list(void) {
   struct list_node_s* current;
   struct list_node_s* following;

   if (Is_empty()) return;
   current = head; 
   following = current->next;
   while (following != NULL) {
#     ifdef DEBUG
	//   printf("Freeing %d\n", current->data);
#     endif
	  free(current);
	  current = following;
	  following = current->next;
   }
#  ifdef DEBUG
   // printf("Freeing %d\n", current->data);
#  endif
   free(current);
}  /* Free_list */

/*-----------------------------------------------------------------*/
int  Is_empty(void) {
   if (head == NULL)
	  return 1;
   else
	  return 0;
}  /* Is_empty */
