//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLANETS 10
#define ALIEN_PROBABILITY 0.05

typedef struct {
    char name[30];
    int inhabitants;
    int defense_level;
} planet_t;

planet_t planets[NUM_PLANETS];

void create_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        sprintf(planets[i].name, "Planet %d", i + 1);
        planets[i].inhabitants = rand() % 1000000 + 1;
        planets[i].defense_level = rand() % 10 + 1;
    }
}

void print_planets() {
    printf("\n---- Alien Invasion Probability Calculator ----\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("\nName: %s", planets[i].name);
        printf("\nInhabitants: %d");
        printf("\nDefense Level: %d", planets[i].defense_level);
    }
}

int main() {
    srand(time(NULL));
    create_planets();
    print_planets();

    int invasion_count = 0;
    for (int i = 0; i < NUM_PLANETS; i++) {
        if (rand() % 100 < ALIEN_PROBABILITY * 100) {
            printf("\n\nAliens have invaded %s!", planets[i].name);
            invasion_count++;
        }
    }

    if (invasion_count == 0) {
        printf("\nNo planets were invaded.");
    } else if (invasion_count == 1) {
        printf("\n%d planet was invaded.", invasion_count);
    } else {
        printf("\n%d planets were invaded.", invasion_count);
    }

    return 0;
}