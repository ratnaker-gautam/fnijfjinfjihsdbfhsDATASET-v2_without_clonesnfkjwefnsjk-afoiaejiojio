//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: genious
//Creative C Performance-Critical Component Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define NUM_THREADS 4

int data[MAX_SIZE];
int num_threads;
pthread_t threads[NUM_THREADS];

void *thread_func(void *arg) {
    int thread_num = *((int *) arg);
    int start_index = MAX_SIZE / NUM_THREADS * thread_num;
    int end_index = start_index + MAX_SIZE / NUM_THREADS;

    for (int i = start_index; i < end_index; i++) {
        data[i] = data[i] * 2;
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_SIZE; i++) {
        data[i] = rand() % 100;
    }

    num_threads = NUM_THREADS;

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", data[i]);
    }

    return 0;
}

/*
Expected Output:
Creative C Performance-Critical Component Program
*/