//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

typedef struct {
    int number;
    int thread_id;
} thread_data;

void *calculate_square(void *arg) {
    thread_data *data = (thread_data *)arg;
    int result = data->number * data->number;
    printf("Thread %d: Square of %d is %d\n", data->thread_id, data->number, result);
    pthread_exit(NULL);
}

void *calculate_cube(void *arg) {
    thread_data *data = (thread_data *)arg;
    int result = data->number * data->number * data->number;
    printf("Thread %d: Cube of %d is %d\n", data->thread_id, data->number, result);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data data[NUM_THREADS];
    
    int numbers[NUM_THREADS] = {1, 2, 3, 4};

    // Create threads to calculate squares
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].number = numbers[i];
        data[i].thread_id = i + 1;

        if (pthread_create(&threads[i], NULL, calculate_square, (void *)&data[i]) != 0) {
            printf("Error creating thread for square calculation\n");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all square threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Create threads to calculate cubes
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].number = numbers[i];
        data[i].thread_id = i + 1;

        if (pthread_create(&threads[i], NULL, calculate_cube, (void *)&data[i]) != 0) {
            printf("Error creating thread for cube calculation\n");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all cube threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All calculations completed successfully.\n");
    return 0;
}