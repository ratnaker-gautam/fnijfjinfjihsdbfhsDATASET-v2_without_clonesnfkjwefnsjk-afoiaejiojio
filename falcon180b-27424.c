//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_THREADS 16
#define MAX_NUM_WORKERS 16

// Worker thread function
void worker_thread(void* data) {
    int* worker_data = data;
    int worker_id = *worker_data;
    char worker_name[16];
    sprintf(worker_name, "Worker %d", worker_id);
    printf("Thread %s started.\n", worker_name);

    // Do some work here
    int work_done = 0;
    for (int i = 0; i < 1000000; i++) {
        work_done += i;
    }

    printf("Thread %s finished with work done: %d\n", worker_name, work_done);
}

// Manager thread function
void manager_thread(void* data) {
    int* manager_data = data;
    int num_threads = *manager_data;
    pthread_t threads[MAX_NUM_THREADS];
    int thread_ids[MAX_NUM_THREADS];

    // Create worker threads
    for (int i = 0; i < num_threads; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, worker_thread, &thread_ids[i]);
    }

    // Wait for worker threads to finish
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s num_threads\n", argv[0]);
        return 1;
    }

    int num_threads = atoi(argv[1]);
    if (num_threads < 1 || num_threads > MAX_NUM_THREADS) {
        printf("Invalid number of threads.\n");
        return 1;
    }

    // Allocate memory for thread data
    int* manager_data = malloc(sizeof(int));
    int* worker_data = malloc(num_threads * sizeof(int));

    // Initialize thread data
    *manager_data = num_threads;
    for (int i = 0; i < num_threads; i++) {
        worker_data[i] = i;
    }

    // Create manager thread
    pthread_t manager_thread;
    pthread_create(&manager_thread, NULL, manager_thread, manager_data);

    // Wait for manager thread to finish
    pthread_join(manager_thread, NULL);

    free(manager_data);
    free(worker_data);

    return 0;
}