//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ROWS 100000
#define NUM_COLUMNS 3

typedef struct {
    int id;
    char name[50];
    int age;
} Record;

Record database[NUM_ROWS];
pthread_mutex_t mutex;

void *thread_function(void *param) {
    int thread_id = *(int *) param;
    int start_row = thread_id * NUM_ROWS / NUM_THREADS;
    int end_row = (thread_id + 1) * NUM_ROWS / NUM_THREADS - 1;

    for (int i = start_row; i <= end_row; i++) {
        pthread_mutex_lock(&mutex);
        printf("Thread %d processing row %d\n", thread_id, i);
        pthread_mutex_unlock(&mutex);

        // Simulate heavy processing
        for (int j = 0; j < 1000000; j++) {
            database[i].id += j;
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_function, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}