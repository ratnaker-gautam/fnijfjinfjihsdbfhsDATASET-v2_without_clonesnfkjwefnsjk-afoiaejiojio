//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define NUM_STARS 1000000
#define NUM_ALIENS 100
#define MIN_DISTANCE 10
#define MAX_DISTANCE 50
#define MIN_PROBABILITY 0.01
#define MAX_PROBABILITY 0.99

typedef struct {
    double distance;
    double probability;
} Alien;

Alien* create_aliens() {
    Alien* aliens = (Alien*) calloc(NUM_ALIENS, sizeof(Alien));
    if (aliens == NULL) {
        fprintf(stderr, "Error allocating memory for aliens\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].distance = (double) (rand() % (MAX_DISTANCE - MIN_DISTANCE + 1)) + MIN_DISTANCE;
        aliens[i].probability = (double) rand() / RAND_MAX;
        aliens[i].probability = ((aliens[i].probability > MAX_PROBABILITY) ? MAX_PROBABILITY : aliens[i].probability);
        aliens[i].probability = ((aliens[i].probability < MIN_PROBABILITY) ? MIN_PROBABILITY : aliens[i].probability);
    }

    return aliens;
}

int main() {
    srand(time(NULL));

    Alien* aliens = create_aliens();
    int num_invasion_attempts = 0;

    printf("Calculating alien invasion probability\n");

    for (int i = 0; i < NUM_STARS; i++) {
        double min_distance = INFINITY;
        double min_probability = 1.0;

        for (int j = 0; j < NUM_ALIENS; j++) {
            if (aliens[j].distance <= MIN_DISTANCE) {
                if (aliens[j].probability < min_probability) {
                    min_distance = aliens[j].distance;
                    min_probability = aliens[j].probability;
                }
            }
        }

        if (min_probability < 0.5) {
            num_invasion_attempts++;
            printf("Aliens detected at star %d with distance %lf and probability %lf\n", i+1, min_distance, min_probability);
        }
    }

    double invasion_probability = (double) num_invasion_attempts / NUM_STARS;
    printf("Alien invasion probability: %lf\n", invasion_probability);

    free(aliens);

    return EXIT_SUCCESS;
}