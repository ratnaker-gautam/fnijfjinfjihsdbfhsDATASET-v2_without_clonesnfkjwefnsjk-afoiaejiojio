//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

/* Function prototypes */
void *runner(void *arg);
void join_threads(pthread_t threads[], int num_threads);
void print_array(int arr[], int size);

/* Global variables */
pthread_t threads[10];
int num_threads = 0;
int max_threads = 10;
int shared_array[100];

/* Mutex for shared array */
pthread_mutex_t array_mutex = PTHREAD_MUTEX_INITIALIZER;

/* Function to run in each thread */
void *runner(void *arg) {
    int thread_num = *(int *) arg;
    int i;

    /* Lock mutex before accessing shared array */
    pthread_mutex_lock(&array_mutex);

    /* Print thread number */
    printf("Thread %d started\n", thread_num);

    /* Fill shared array with random numbers */
    for (i = 0; i < 10; i++) {
        shared_array[thread_num * 10 + i] = rand() % 100;
    }

    /* Unlock mutex */
    pthread_mutex_unlock(&array_mutex);

    /* Exit thread */
    return NULL;
}

/* Function to join all threads */
void join_threads(pthread_t threads[], int num_threads) {
    int i;

    /* Join each thread */
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
}

/* Function to print shared array */
void print_array(int arr[], int size) {
    int i;

    /* Print array elements */
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    /* Print newline character */
    printf("\n");
}

/* Main function */
int main() {
    int i;

    /* Initialize random seed */
    srand(time(NULL));

    /* Create threads */
    for (i = 0; i < max_threads; i++) {
        pthread_create(&threads[i], NULL, runner, &i);
        num_threads++;
    }

    /* Join threads */
    join_threads(threads, num_threads);

    /* Print shared array */
    print_array(shared_array, 100);

    /* Exit program */
    return 0;
}