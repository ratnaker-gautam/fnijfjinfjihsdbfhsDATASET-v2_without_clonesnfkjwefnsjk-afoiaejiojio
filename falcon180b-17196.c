//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 100
#define MAX_CITIES 100
#define MAX_YEARS 100

struct city {
    char name[100];
    int population;
    int defense;
};

struct alien {
    char name[100];
    int strength;
    int speed;
};

void init_aliens(struct alien aliens[MAX_ALIENS]) {
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].strength = rand() % 10 + 1;
        aliens[i].speed = rand() % 10 + 1;
        sprintf(aliens[i].name, "Alien %d", i + 1);
    }
}

void init_cities(struct city cities[MAX_CITIES]) {
    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].population = rand() % 100000 + 10000;
        cities[i].defense = rand() % 10 + 1;
        sprintf(cities[i].name, "City %d", i + 1);
    }
}

int main() {
    srand(time(NULL));

    struct city cities[MAX_CITIES];
    init_cities(cities);

    struct alien aliens[MAX_ALIENS];
    init_aliens(aliens);

    int year = 1;
    int invasions = 0;

    while (year <= MAX_YEARS) {
        printf("Year %d:\n", year);

        for (int i = 0; i < MAX_ALIENS; i++) {
            if (aliens[i].strength > cities[i % MAX_CITIES].defense) {
                printf("%s has been invaded by %s!\n", cities[i % MAX_CITIES].name, aliens[i].name);
                invasions++;
            }
        }

        year++;
    }

    printf("Total invasions: %d\n", invasions);

    return 0;
}