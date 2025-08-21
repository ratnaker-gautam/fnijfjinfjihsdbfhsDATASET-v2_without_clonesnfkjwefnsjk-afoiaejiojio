//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define NUM_INVASIONS 1000000

typedef struct {
    int thread_id;
    int invasions_detected;
} thread_data_t;

void *invasion_detector(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int thread_id = data->thread_id;
    int invasions_detected = 0;

    srand(thread_id);

    for (int i = 0; i < NUM_INVASIONS; i++) {
        int random_number = rand() % 100;
        if (random_number == 42) {
            invasions_detected++;
        }
    }

    data->invasions_detected = invasions_detected;

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].invasions_detected = 0;

        pthread_create(&threads[i], NULL, invasion_detector, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_invasions_detected = 0;

    for (int i = 0; i < NUM_THREADS; i++) {
        total_invasions_detected += thread_data[i].invasions_detected;
    }

    double probability_of_invasion = ((double) total_invasions_detected / NUM_INVASIONS) * 100;

    printf("Probability of alien invasion: %.2f%%\n", probability_of_invasion);

    return 0;
}