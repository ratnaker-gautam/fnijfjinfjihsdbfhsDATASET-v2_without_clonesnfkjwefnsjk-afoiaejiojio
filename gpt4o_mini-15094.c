//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define MAX_SEQUENCE 20

void *generate_sequence(void *arg);
void *print_statistics(void *arg);
void peaceful_sleep(int seconds);

typedef struct {
    int thread_id;
    int sequence[MAX_SEQUENCE];
    int length;
} ThreadData;

typedef struct {
    int results[NUM_THREADS];
} Statistics;

pthread_mutex_t mutex_sequence;
Statistics stats;

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    
    // Initialize mutex
    pthread_mutex_init(&mutex_sequence, NULL);

    // Create threads to generate sequences
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].length = 0;  // Initialize length to 0
        pthread_create(&threads[i], NULL, generate_sequence, (void *)&thread_data[i]);
    }

    // Create a thread to print Statistics
    pthread_t stats_thread;
    pthread_create(&stats_thread, NULL, print_statistics, NULL);

    // Wait for all sequence generating threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Signal statistics thread to proceed
    pthread_mutex_lock(&mutex_sequence);
    stats.results[0] = 1;  // Dummy signal, just to wake the stats thread.
    pthread_mutex_unlock(&mutex_sequence);

    // Wait for statistics thread to finish
    pthread_join(stats_thread, NULL);

    // Clean up mutex
    pthread_mutex_destroy(&mutex_sequence);

    return 0;
}

void *generate_sequence(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int sum = 0;

    // Generate a simple sequence of numbers
    for (int i = 0; i < MAX_SEQUENCE; i++) {
        data->sequence[i] = data->thread_id + i;
        sum += data->sequence[i];
        peaceful_sleep(1);
    }

    // Store sum in the stats
    pthread_mutex_lock(&mutex_sequence);
    stats.results[data->thread_id] = sum;
    pthread_mutex_unlock(&mutex_sequence);

    printf("Thread %d: Generated sequence: ", data->thread_id);
    for (int i = 0; i < MAX_SEQUENCE; i++) {
        printf("%d ", data->sequence[i]);
    }
    printf("\n");
    
    return NULL;
}

void *print_statistics(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex_sequence);
        if (stats.results[0] == 1) { // Check for dummy signal to start printing
            printf("Statistics:\n");
            for (int i = 0; i < NUM_THREADS; i++) {
                printf("Thread %d sum: %d\n", i, stats.results[i]);
            }
            pthread_mutex_unlock(&mutex_sequence);
            break;  // Exit the loop after printing
        }
        pthread_mutex_unlock(&mutex_sequence);
        peaceful_sleep(1);
    }
    return NULL;
}

void peaceful_sleep(int seconds) {
    sleep(seconds);
}