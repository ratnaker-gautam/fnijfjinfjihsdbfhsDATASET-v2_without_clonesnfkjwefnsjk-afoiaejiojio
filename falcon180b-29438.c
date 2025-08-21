//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_STARS 1000
#define NUM_PLANETS 100
#define NUM_ALIENS 50

// Function prototypes
void generate_universe(void);
void explore_star(int star_index);
void explore_planet(int planet_index);
void encounter_alien(int alien_index);

int main(void) {
    srand(time(NULL));

    generate_universe();

    return 0;
}

void generate_universe(void) {
    int i;
    for (i = 0; i < NUM_STARS; i++) {
        printf("Star %d has been created.\n", i + 1);
    }

    for (i = 0; i < NUM_PLANETS; i++) {
        int star_index = rand() % NUM_STARS;
        printf("Planet %d orbits Star %d.\n", i + 1, star_index + 1);
    }

    for (i = 0; i < NUM_ALIENS; i++) {
        int planet_index = rand() % NUM_PLANETS;
        printf("Alien %d lives on Planet %d.\n", i + 1, planet_index + 1);
    }
}

void explore_star(int star_index) {
    printf("You are exploring Star %d.\n", star_index + 1);
}

void explore_planet(int planet_index) {
    printf("You are exploring Planet %d.\n", planet_index + 1);
}

void encounter_alien(int alien_index) {
    printf("You have encountered Alien %d.\n", alien_index + 1);
}