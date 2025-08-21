//Falcon-180B DATASET v1.0 Category: Data mining ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10

/* Global variables */
int num_threads;
int data_size;
int *data;
int *results;
int *thread_ids;

/* Function prototypes */
void *mine_data(void *arg);
void print_results();

int main(int argc, char **argv) {
    if (argc!= 3) {
        printf("Usage: %s <data_size> <num_threads>\n", argv[0]);
        exit(1);
    }

    data_size = atoi(argv[1]);
    num_threads = atoi(argv[2]);

    data = (int *) malloc(data_size * sizeof(int));
    results = (int *) malloc(num_threads * sizeof(int));
    thread_ids = (int *) malloc(num_threads * sizeof(int));

    srand(time(NULL));
    for (int i = 0; i < data_size; i++) {
        data[i] = rand() % 100;
    }

    pthread_t threads[MAX_THREADS];
    int thread_count = 0;

    for (int i = 0; i < num_threads; i++) {
        int *thread_data = (int *) malloc(data_size / num_threads * sizeof(int));
        int start_index = i * data_size / num_threads;
        int end_index = (i == num_threads - 1)? data_size : (i + 1) * data_size / num_threads;
        for (int j = start_index; j < end_index; j++) {
            thread_data[j - start_index] = data[j];
        }

        thread_ids[i] = i;
        pthread_create(&threads[thread_count++], NULL, mine_data, thread_data);
    }

    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    print_results();

    return 0;
}

void *mine_data(void *arg) {
    int *thread_data = (int *) arg;
    int thread_id = *(int *) arg;
    free(arg);

    int sum = 0;
    for (int i = 0; i < data_size / num_threads; i++) {
        sum += thread_data[i];
    }

    results[thread_id] = sum;
    return NULL;
}

void print_results() {
    printf("Thread ID | Sum\n");
    for (int i = 0; i < num_threads; i++) {
        printf("%d | %d\n", thread_ids[i], results[i]);
    }
}