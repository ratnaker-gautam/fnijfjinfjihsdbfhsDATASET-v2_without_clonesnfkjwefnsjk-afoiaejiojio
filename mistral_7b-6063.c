//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ALIENS 10
#define NUM_PROBABILITIES 5
#define MIN_PROBABILITY 0.1
#define MAX_PROBABILITY 0.9

typedef struct {
    char name[20];
    float probability;
} Alien;

void generate_aliens(Alien aliens[NUM_ALIENS]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_ALIENS; i++) {
        sprintf(aliens[i].name, "Alien %d", i + 1);
        aliens[i].probability = (float) rand() / RAND_MAX * (MAX_PROBABILITY - MIN_PROBABILITY) + MIN_PROBABILITY;
    }
}

void print_aliens(Alien aliens[NUM_ALIENS]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        printf("%s: %.2f\n", aliens[i].name, aliens[i].probability);
    }
}

void calculate_invasion_probability(Alien aliens[NUM_ALIENS], int num_waves, float* invasion_probability) {
    for (int wave = 0; wave < num_waves; wave++) {
        int alien_index = rand() % NUM_ALIENS;
        *invasion_probability += aliens[alien_index].probability;
    }
    *invasion_probability /= num_waves;
}

int main() {
    Alien aliens[NUM_ALIENS];
    srand(time(NULL));

    generate_aliens(aliens);
    print_aliens(aliens);

    int num_waves = 5;
    float invasion_probability = 0.0;
    calculate_invasion_probability(aliens, num_waves, &invasion_probability);

    printf("Invasion probability: %.2f\n", invasion_probability);

    return 0;
}