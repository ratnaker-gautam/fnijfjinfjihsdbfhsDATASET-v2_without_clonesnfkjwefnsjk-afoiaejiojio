//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>

#define UNIVERSE_SIZE 10000000
#define PLANET_COUNT 10000
#define YEAR 365
#define DAY 24
#define HOUR 60
#define MINUTE 60

struct planet {
    char name[64];
    int life_form_count;
};

struct planet universe[PLANET_COUNT];
int life_form_count = 0;
int invasion_count = 0;

void generate_universe() {
    srand(time(NULL));
    for (int i = 0; i < PLANET_COUNT; i++) {
        sprintf(universe[i].name, "Planet %d", i + 1);
        universe[i].life_form_count = rand() % 100;
        life_form_count += universe[i].life_form_count;
    }
}

void update_universe(int years) {
    for (int i = 0; i < PLANET_COUNT; i++) {
        if (universe[i].life_form_count > 0) {
            int chance = rand() % 100;
            if (chance < 5) {
                universe[i].life_form_count++;
            }
        }
    }
}

void check_invasion() {
    for (int i = 0; i < PLANET_COUNT; i++) {
        if (universe[i].life_form_count > 0) {
            int chance = rand() % 100;
            if (chance < 1) {
                invasion_count++;
                printf("Invasion detected on Planet %s!\n", universe[i].name);
            }
        }
    }
}

int main() {
    generate_universe();
    int years = 0;
    while (years < 100) {
        update_universe(1);
        check_invasion();
        years++;
    }
    printf("Total invasions detected: %d\n", invasion_count);
    return 0;
}