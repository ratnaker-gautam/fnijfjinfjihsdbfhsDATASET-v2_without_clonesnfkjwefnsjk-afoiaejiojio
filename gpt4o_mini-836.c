//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define NUM_THREADS 4 
#define ARRAY_SIZE 100000
#define CHUNK_SIZE (ARRAY_SIZE / NUM_THREADS)

int array[ARRAY_SIZE];
long long global_sum = 0;
pthread_mutex_t mutex;

void *calculate_sum(void *thread_id) {
    int tid = *(int *)thread_id;
    long long local_sum = 0;

    int start_index = tid * CHUNK_SIZE;
    int end_index = start_index + CHUNK_SIZE;

    for (int i = start_index; i < end_index; i++) {
        local_sum += array[i];
    }

    pthread_mutex_lock(&mutex);
    global_sum += local_sum;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void init_array() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; 
    }
}

void print_array() {
    printf("Array contents:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", array[i]);
    }
    printf("\n...\nTotal elements: %d\n", ARRAY_SIZE);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    memset(thread_ids, 0, sizeof(thread_ids));
    pthread_mutex_init(&mutex, NULL);

    init_array();
    print_array();

    clock_t start_time = clock();

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, calculate_sum, &thread_ids[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_t end_time = clock();
    double time_spent = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Global sum: %lld\n", global_sum);
    printf("Time taken: %f seconds\n", time_spent);

    pthread_mutex_destroy(&mutex);
    return 0;
}