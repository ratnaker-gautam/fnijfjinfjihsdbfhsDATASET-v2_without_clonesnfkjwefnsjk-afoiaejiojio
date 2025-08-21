//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 4
#define MAX_ELEMENTS 10000
#define ELEMENT_SIZE 10

typedef struct {
    int id;
    int start;
    int end;
} thread_data_t;

int arr[MAX_ELEMENTS];

void *search_thread(void *data) {
    thread_data_t *td = (thread_data_t *)data;

    int start = td->start;
    int end = td->end;

    for (int i = start; i <= end; i++) {
        if (arr[i] == td->id) {
            printf("Element %d found in thread %d\n", td->id, td->id);
            return NULL;
        }
    }

    printf("Element %d not found in thread %d\n", td->id, td->id);
    return NULL;
}

int main() {
    int i;

    for (i = 0; i < MAX_ELEMENTS; i++) {
        arr[i] = rand() % MAX_ELEMENTS;
    }

    printf("Initial array:\n");
    for (i = 0; i < MAX_ELEMENTS; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    pthread_t threads[MAX_THREADS];
    thread_data_t tdata[MAX_THREADS];

    int num_threads = 0;

    for (i = 0; i < MAX_ELEMENTS; i++) {
        int id = arr[i];

        if (num_threads >= MAX_THREADS) {
            break;
        }

        tdata[num_threads].id = id;
        tdata[num_threads].start = i;
        tdata[num_threads].end = i + ELEMENT_SIZE;

        if (i + ELEMENT_SIZE >= MAX_ELEMENTS) {
            tdata[num_threads].end = MAX_ELEMENTS - 1;
        }

        num_threads++;

        pthread_create(&threads[num_threads - 1], NULL, search_thread, &tdata[num_threads - 1]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}