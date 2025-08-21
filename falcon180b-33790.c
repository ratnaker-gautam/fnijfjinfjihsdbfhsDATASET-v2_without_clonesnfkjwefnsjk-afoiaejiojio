//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_ATTACKS 100
#define MAX_CITIES 50

struct alien {
    char name[20];
    int strength;
    int intelligence;
    int aggression;
};

struct city {
    char name[20];
    int population;
    int defense;
};

struct attack {
    int alien_id;
    int city_id;
    int damage;
};

void generate_aliens(struct alien aliens[]) {
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].strength = rand() % 100;
        aliens[i].intelligence = rand() % 100;
        aliens[i].aggression = rand() % 100;
        sprintf(aliens[i].name, "Alien %d", i+1);
    }
}

void generate_cities(struct city cities[]) {
    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].population = rand() % 100000;
        cities[i].defense = rand() % 100;
        sprintf(cities[i].name, "City %d", i+1);
    }
}

void generate_attacks(struct attack attacks[], struct alien aliens[], struct city cities[]) {
    for (int i = 0; i < MAX_ATTACKS; i++) {
        int alien_id = rand() % MAX_ALIENS;
        int city_id = rand() % MAX_CITIES;
        int damage = rand() % (cities[city_id].defense + 1);
        attacks[i].alien_id = alien_id;
        attacks[i].city_id = city_id;
        attacks[i].damage = damage;
    }
}

void print_aliens(struct alien aliens[]) {
    for (int i = 0; i < MAX_ALIENS; i++) {
        printf("%s (%d, %d, %d)\n", aliens[i].name, aliens[i].strength, aliens[i].intelligence, aliens[i].aggression);
    }
}

void print_cities(struct city cities[]) {
    for (int i = 0; i < MAX_CITIES; i++) {
        printf("%s (%d, %d)\n", cities[i].name, cities[i].population, cities[i].defense);
    }
}

void print_attacks(struct attack attacks[], struct city cities[], struct alien aliens[]) {
    for (int i = 0; i < MAX_ATTACKS; i++) {
        printf("%s attacked %s with %d damage\n", aliens[attacks[i].alien_id].name, cities[attacks[i].city_id].name, attacks[i].damage);
    }
}

int main() {
    srand(time(NULL));
    struct alien aliens[MAX_ALIENS];
    struct city cities[MAX_CITIES];
    struct attack attacks[MAX_ATTACKS];

    generate_aliens(aliens);
    generate_cities(cities);
    generate_attacks(attacks, aliens, cities);

    printf("Alien Invasion Probability Calculator\n");
    printf("Aliens:\n");
    print_aliens(aliens);
    printf("\nCities:\n");
    print_cities(cities);
    printf("\nAttacks:\n");
    print_attacks(attacks, cities, aliens);

    return 0;
}