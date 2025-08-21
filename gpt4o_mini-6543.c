//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 5
#define MAX_UFO_SIGHTINGS 100
#define MAX_GOV_SECRECY 10
#define MAX_ENV_SCORE 100

typedef struct {
    int thread_id;
    double probability;
} ThreadData;

double calculate_probability(int ufo_sightings, int gov_secrecy, int environmental_score) {
    double invasion_probability = ((double)ufo_sightings / MAX_UFO_SIGHTINGS) * 
        ((double)(MAX_GOV_SECRECY - gov_secrecy) / MAX_GOV_SECRECY) * 
        ((double)environmental_score / MAX_ENV_SCORE);

    return invasion_probability * 100; // Convert to percentage
}

void* compute_invasion_probability(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    srand(time(NULL) ^ pthread_self()); // Unique seed for each thread

    int ufo_sightings = rand() % (MAX_UFO_SIGHTINGS + 1);
    int gov_secrecy = rand() % (MAX_GOV_SECRECY + 1);
    int environmental_score = rand() % (MAX_ENV_SCORE + 1);

    data->probability = calculate_probability(ufo_sightings, gov_secrecy, environmental_score);

    printf("Thread %d: UFO Sightings: %d, Government Secrecy: %d, Env. Score: %d, Invasion Probability: %.2f%%\n",
           data->thread_id, ufo_sightings, gov_secrecy, environmental_score, data->probability);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    printf("Alien Invasion Probability Calculator\n");
    printf("Calculating probabilities for %d threads...\n", NUM_THREADS);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        pthread_create(&threads[i], NULL, compute_invasion_probability, (void*)&thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads completed calculations.\n");
    return 0;
}