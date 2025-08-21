//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 4

int data[MAX_SIZE];
int num_threads = 0;

void *runner(void *arg) {
    int thread_id = *(int *) arg;
    int start_index = thread_id * MAX_SIZE / MAX_THREADS;
    int end_index = (thread_id + 1) * MAX_SIZE / MAX_THREADS;

    for (int i = start_index; i < end_index; i++) {
        data[i] = i * 2;
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_t thread_id;
        int ret = pthread_create(&thread_id, NULL, runner, &i);

        if (ret!= 0) {
            printf("Error creating thread: %d\n", ret);
            return 1;
        }

        num_threads++;
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(i, NULL);
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        if (data[i]!= i * 2) {
            printf("Error: Data mismatch at index %d\n", i);
            return 1;
        }
    }

    printf("All tests passed!\n");
    return 0;
}