//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WORKERS 10
#define NUM_ITERATIONS 1000000

struct worker_data {
    int worker_id;
    int num_iterations;
    double probability;
};

void *worker_thread(void *data) {
    struct worker_data *worker_data = data;
    int i;
    double sum = 0.0;

    for (i = 0; i < worker_data->num_iterations; i++) {
        double x = rand() / (double) RAND_MAX;
        double y = rand() / (double) RAND_MAX;
        if (x * x + y * y <= 1.0) {
            sum += 1.0;
        }
    }

    worker_data->probability = 4.0 * sum / (double) worker_data->num_iterations;

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_WORKERS];
    struct worker_data worker_data[NUM_WORKERS];
    int i;
    double total_probability = 0.0;
    time_t start_time, end_time;

    srand(time(NULL));

    start_time = time(NULL);

    for (i = 0; i < NUM_WORKERS; i++) {
        worker_data[i].worker_id = i + 1;
        worker_data[i].num_iterations = NUM_ITERATIONS / NUM_WORKERS;
        pthread_create(&threads[i], NULL, worker_thread, &worker_data[i]);
    }

    for (i = 0; i < NUM_WORKERS; i++) {
        pthread_join(threads[i], NULL);
        total_probability += worker_data[i].probability;
    }

    end_time = time(NULL);

    printf("Alien invasion probability: %.2f%%\n", total_probability * 100.0);
    printf("Time taken: %ld seconds\n", end_time - start_time);

    return 0;
}