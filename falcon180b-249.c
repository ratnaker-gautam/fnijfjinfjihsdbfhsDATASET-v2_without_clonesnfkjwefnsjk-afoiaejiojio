//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 100
#define MAX_ATTACKS 100
#define MAX_CITIES 100

struct alien {
    char name[50];
    int strength;
    int intelligence;
    int aggression;
};

struct attack {
    int year;
    int city;
    int damage;
};

struct city {
    char name[50];
    int population;
    int defense;
};

void generate_aliens(struct alien aliens[]) {
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].strength = rand() % 101;
        aliens[i].intelligence = rand() % 101;
        aliens[i].aggression = rand() % 101;
        sprintf(aliens[i].name, "Alien %d", i + 1);
    }
}

void generate_attacks(struct attack attacks[], int num_attacks) {
    for (int i = 0; i < num_attacks; i++) {
        attacks[i].year = rand() % 2000 + 2022;
        attacks[i].city = rand() % MAX_CITIES;
        attacks[i].damage = rand() % 101;
    }
}

void generate_cities(struct city cities[]) {
    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].population = rand() % 1000000;
        cities[i].defense = rand() % 101;
        sprintf(cities[i].name, "City %d", i + 1);
    }
}

int main() {
    srand(time(NULL));

    struct alien aliens[MAX_ALIENS];
    generate_aliens(aliens);

    struct attack attacks[MAX_ATTACKS];
    int num_attacks = rand() % 10 + 1;
    generate_attacks(attacks, num_attacks);

    struct city cities[MAX_CITIES];
    generate_cities(cities);

    printf("Alien Invasion Probability Calculator\n");
    printf("Number of Aliens: %d\n", MAX_ALIENS);
    printf("Number of Attacks: %d\n", num_attacks);
    printf("Number of Cities: %d\n", MAX_CITIES);

    for (int i = 0; i < num_attacks; i++) {
        printf("Attack %d:\n", i + 1);
        printf("Year: %d\n", attacks[i].year);
        printf("City: %s\n", cities[attacks[i].city].name);
        printf("Damage: %d\n\n", attacks[i].damage);
    }

    return 0;
}