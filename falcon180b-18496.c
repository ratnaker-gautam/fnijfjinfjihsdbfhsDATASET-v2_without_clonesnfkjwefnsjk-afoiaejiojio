//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define INVASION_THRESHOLD 0.5
#define NUM_ALIENS 1000
#define NUM_YEARS 100

enum alien_type {
    FRIENDLY,
    HOSTILE
};

struct alien {
    enum alien_type type;
    char name[20];
};

void populate_aliens(struct alien aliens[]) {
    int i;
    for (i = 0; i < NUM_ALIENS; i++) {
        aliens[i].type = (rand() % 2)? FRIENDLY : HOSTILE;
        sprintf(aliens[i].name, "Alien %d", i + 1);
    }
}

int is_hostile(struct alien alien) {
    return alien.type == HOSTILE;
}

int count_hostiles(struct alien aliens[]) {
    int count = 0;
    int i;
    for (i = 0; i < NUM_ALIENS; i++) {
        if (is_hostile(aliens[i])) {
            count++;
        }
    }
    return count;
}

int main() {
    struct alien aliens[NUM_ALIENS];
    populate_aliens(aliens);

    int num_invasions = 0;
    int num_years = 0;

    while (num_years < NUM_YEARS) {
        num_years++;

        int num_hostiles = count_hostiles(aliens);
        if ((double)num_hostiles / NUM_ALIENS >= INVASION_THRESHOLD) {
            num_invasions++;
        }

        printf("Year %d: %d out of %d aliens are hostile.\n", num_years, num_hostiles, NUM_ALIENS);
    }

    printf("Over the course of %d years, there were %d potential alien invasions.\n", NUM_YEARS, num_invasions);

    return 0;
}