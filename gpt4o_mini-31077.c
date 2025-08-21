//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define DATA_SIZE 1000

typedef struct {
    double *data;
    int start_index;
    int end_index;
    double average;
} thread_data;

void *calculate_average(void *arg) {
    thread_data *t_data = (thread_data *)arg;
    double sum = 0.0;
    int count = t_data->end_index - t_data->start_index;

    for (int i = t_data->start_index; i < t_data->end_index; i++) {
        sum += t_data->data[i];
    }

    t_data->average = sum / count;
    pthread_exit(NULL);
}

int main() {
    srand(time(NULL));
    double data[DATA_SIZE];
    
    // Generate random data
    for (int i = 0; i < DATA_SIZE; i++) {
        data[i] = rand() % 100 + (double)(rand() % 100) / 100; // Random values between 0 and 100
    }

    pthread_t threads[NUM_THREADS];
    thread_data thread_params[NUM_THREADS];
    int chunk_size = DATA_SIZE / NUM_THREADS;

    // Create threads to calculate averages
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_params[i].data = data;
        thread_params[i].start_index = i * chunk_size;
        thread_params[i].end_index = (i == NUM_THREADS - 1) ? DATA_SIZE : (i + 1) * chunk_size;
        
        if (pthread_create(&threads[i], NULL, calculate_average, (void *)&thread_params[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Collect results and calculate overall average
    double overall_average = 0.0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        overall_average += thread_params[i].average;
        printf("Thread %d Average: %f\n", i, thread_params[i].average);
    }

    overall_average /= NUM_THREADS;
    printf("Overall Average: %f\n", overall_average);

    return 0;
}