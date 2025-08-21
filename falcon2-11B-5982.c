//Falcon2-11B DATASET v1.0 Category: Greedy Algorithms ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_THREADS 4

int *thread_data;
int num_elements;

void *thread_function(void *data) {
    int thread_id = *(int *)data;
    int *start = thread_data + thread_id * num_elements;
    int *end = thread_data + (thread_id + 1) * num_elements;

    int max_sum = 0;
    int sum = 0;
    for (int i = 0; i < num_elements; i++) {
        sum += start[i];
        max_sum = sum > max_sum? sum : max_sum;
    }

    thread_data[thread_id] = max_sum;
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_data_array[NUM_THREADS][num_elements];
    int max_sum = 0;

    num_elements = 10; // Change this to test different sizes

    for (int i = 0; i < num_elements; i++) {
        thread_data_array[0][i] = (rand() % 100) - 50;
        thread_data_array[1][i] = (rand() % 100) - 50;
        thread_data_array[2][i] = (rand() % 100) - 50;
        thread_data_array[3][i] = (rand() % 100) - 50;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        int *data = thread_data_array[i];
        pthread_create(&threads[i], NULL, thread_function, (void *)&data);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        max_sum = thread_data_array[i][num_elements - 1] > max_sum? thread_data_array[i][num_elements - 1] : max_sum;
    }

    printf("Max sum: %d\n", max_sum);

    return 0;
}