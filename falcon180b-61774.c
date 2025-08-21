//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_ALIENS 1000
#define MIN_ALIEN_STRENGTH 1
#define MAX_ALIEN_STRENGTH 100
#define MIN_EARTH_STRENGTH 1
#define MAX_EARTH_STRENGTH 100
#define NUM_TRIALS 1000

struct Alien {
    int strength;
    int invasion_success;
};

struct Earth {
    int strength;
    int defense_success;
};

int main() {
    srand(time(NULL));

    struct Alien aliens[MAX_NUM_ALIENS];
    for (int i = 0; i < MAX_NUM_ALIENS; i++) {
        aliens[i].strength = rand() % (MAX_ALIEN_STRENGTH - MIN_ALIEN_STRENGTH + 1) + MIN_ALIEN_STRENGTH;
        aliens[i].invasion_success = 0;
    }

    struct Earth earth;
    earth.strength = rand() % (MAX_EARTH_STRENGTH - MIN_EARTH_STRENGTH + 1) + MIN_EARTH_STRENGTH;
    earth.defense_success = 0;

    int num_successful_invasions = 0;

    for (int i = 0; i < NUM_TRIALS; i++) {
        if (aliens[i].strength > earth.strength) {
            aliens[i].invasion_success = 1;
            num_successful_invasions++;
        } else {
            aliens[i].invasion_success = 0;
        }

        if (earth.strength > aliens[i].strength) {
            earth.defense_success++;
        }
    }

    double probability_of_successful_invasion = ((double) num_successful_invasions / NUM_TRIALS) * 100;

    printf("Probability of successful alien invasion: %.2f%%\n", probability_of_successful_invasion);

    return 0;
}