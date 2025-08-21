//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define NUM_PLANETS 10
#define MIN_UFO_COUNT 1
#define MAX_UFO_COUNT 10
#define MIN_PROBABILITY 0.01
#define MAX_PROBABILITY 0.99
#define SEED 12345

typedef struct {
    int name;
    double probability;
} Planet;

Planet planets[NUM_PLANETS];

void initialize_planets() {
    int i;
    srand(SEED);
    for (i = 0; i < NUM_PLANETS; i++) {
        planets[i].name = i + 1;
        planets[i].probability = rand() * ((MAX_PROBABILITY - MIN_PROBABILITY) / RAND_MAX) + MIN_PROBABILITY;
    }
}

void print_planets() {
    int i;
    for (i = 0; i < NUM_PLANETS; i++) {
        printf("%d. Planet %d: Probability of Alien Invasion: %.2f%%\n", i + 1, planets[i].name, planets[i].probability * 100);
    }
}

int main() {
    int ufo_count, i;
    double total_probability;
    bool invasion_occurred = false;

    initialize_planets();
    print_planets();

    ufo_count = rand() % (MAX_UFO_COUNT - MIN_UFO_COUNT + 1) + MIN_UFO_COUNT;
    total_probability = 0;

    for (i = 0; i < ufo_count; i++) {
        double random_number = rand() * ((1 - total_probability) / RAND_MAX);
        int index = 0;

        while (total_probability + planets[index].probability < random_number) {
            index++;
        }

        printf("\nAliens have chosen to invade Planet %d!\n", planets[index].name);
        invasion_occurred = true;
        total_probability += planets[index].probability;
    }

    if (!invasion_occurred) {
        printf("No invasion occurred this time.\n");
    }

    return 0;
}