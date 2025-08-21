//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 100
#define MAX_CITIES 100
#define MAX_DEFENSES 100
#define MAX_CIVILIANS 1000
#define MAX_YEARS 100

struct alien {
    char name[50];
    int strength;
};

struct city {
    char name[50];
    int population;
    int defense;
};

struct defense {
    char name[50];
    int strength;
};

struct civilian {
    char name[50];
    int age;
    int gender;
};

int main() {
    srand(time(NULL));

    struct alien aliens[MAX_ALIENS];
    int num_aliens = 0;
    int i;

    for (i = 0; i < MAX_ALIENS; i++) {
        aliens[i].strength = rand() % 100;
        if (aliens[i].strength > 0) {
            num_aliens++;
        }
    }

    struct city cities[MAX_CITIES];
    int num_cities = 0;
    int j;

    for (j = 0; j < MAX_CITIES; j++) {
        cities[j].population = rand() % 100000;
        cities[j].defense = rand() % 100;
        if (cities[j].population > 0) {
            num_cities++;
        }
    }

    struct defense defenses[MAX_DEFENSES];
    int num_defenses = 0;
    int k;

    for (k = 0; k < MAX_DEFENSES; k++) {
        defenses[k].strength = rand() % 100;
        if (defenses[k].strength > 0) {
            num_defenses++;
        }
    }

    struct civilian civilians[MAX_CIVILIANS];
    int num_civilians = 0;
    int l;

    for (l = 0; l < MAX_CIVILIANS; l++) {
        civilians[l].age = rand() % 100;
        civilians[l].gender = rand() % 2;
        if (civilians[l].age > 0) {
            num_civilians++;
        }
    }

    int year = 0;
    int invasion = 0;

    while (year < MAX_YEARS && invasion == 0) {
        printf("Year %d:\n", year + 1);

        int total_strength = 0;
        int total_defense = 0;

        for (i = 0; i < num_aliens; i++) {
            total_strength += aliens[i].strength;
        }

        for (j = 0; j < num_cities; j++) {
            total_defense += cities[j].defense;
        }

        if (total_strength > total_defense) {
            printf("The aliens have invaded!\n");
            invasion = 1;
        } else {
            printf("No invasion this year.\n");
        }

        year++;
    }

    if (invasion == 1) {
        printf("The aliens have taken over Earth.\n");
    } else {
        printf("Earth remains free from alien invasion.\n");
    }

    return 0;
}