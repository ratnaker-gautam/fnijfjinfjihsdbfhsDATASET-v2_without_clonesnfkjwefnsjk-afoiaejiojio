//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_ELEMENTS 1000
#define SEARCH_VALUE 42

int arr[MAX_ELEMENTS];
int num_elements = 0;

void *search_thread(void *param);

int main() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        arr[i] = rand() % MAX_ELEMENTS;
    }
    num_elements = MAX_ELEMENTS;

    int thread_ids[MAX_THREADS];
    pthread_t threads[MAX_THREADS];

    int rc;
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, search_thread, (void *)i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
        thread_ids[i] = i;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join with thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("Search completed\n");
    return 0;
}

void *search_thread(void *param) {
    int thread_id = *(int *)param;
    int start_index = thread_id * (MAX_ELEMENTS / MAX_THREADS);
    int end_index = (thread_id + 1) * (MAX_ELEMENTS / MAX_THREADS);

    int i;
    for (i = start_index; i < end_index; i++) {
        if (arr[i] == SEARCH_VALUE) {
            printf("Thread %d found search value %d at index %d\n", thread_id, SEARCH_VALUE, i);
            return NULL;
        }
    }

    printf("Thread %d did not find search value %d\n", thread_id, SEARCH_VALUE);
    return NULL;
}