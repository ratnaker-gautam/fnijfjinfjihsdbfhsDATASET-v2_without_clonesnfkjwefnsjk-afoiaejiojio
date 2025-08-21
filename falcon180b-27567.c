//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define MAX_THREADS 8
#define MAX_DATA_SIZE 1000000

// Global data
int data[MAX_DATA_SIZE];
int data_size = 0;

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Function prototypes
void *thread_func(void *arg);
void add_data(int value);
void print_data();

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    // Initialize random seed
    srand(time(NULL));

    // Add some initial data
    for (i = 0; i < 100; i++) {
        add_data(rand() % 100);
    }

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_data();

    return 0;
}

void *thread_func(void *arg) {
    int i;

    // Add some data
    for (i = 0; i < 100; i++) {
        add_data(rand() % 100);
    }

    return NULL;
}

void add_data(int value) {
    pthread_mutex_lock(&mutex);
    data[data_size++] = value;
    pthread_mutex_unlock(&mutex);
}

void print_data() {
    int i;

    pthread_mutex_lock(&mutex);
    for (i = 0; i < data_size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
    pthread_mutex_unlock(&mutex);
}