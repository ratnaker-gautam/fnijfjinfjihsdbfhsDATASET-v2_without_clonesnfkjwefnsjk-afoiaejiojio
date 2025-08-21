//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_CITIES 100
#define MAX_ATTACKS 1000

typedef struct {
    int x;
    int y;
    int population;
    int defense;
} City;

typedef struct {
    int x;
    int y;
    int health;
    int attack;
} Alien;

City cities[MAX_CITIES];
Alien aliens[MAX_ALIENS];
int num_cities;
int num_aliens;

void init_cities() {
    srand(time(NULL));
    num_cities = rand() % MAX_CITIES + 1;
    for (int i = 0; i < num_cities; i++) {
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
        cities[i].population = rand() % 1000 + 1;
        cities[i].defense = rand() % 100 + 1;
    }
}

void init_aliens() {
    num_aliens = rand() % MAX_ALIENS + 1;
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].x = rand() % 100;
        aliens[i].y = rand() % 100;
        aliens[i].health = rand() % 100 + 1;
        aliens[i].attack = rand() % 100 + 1;
    }
}

void print_city(int index) {
    printf("City %d:\n", index + 1);
    printf("Population: %d\n", cities[index].population);
    printf("Defense: %d\n", cities[index].defense);
}

void print_alien(int index) {
    printf("Alien %d:\n", index + 1);
    printf("Health: %d\n", aliens[index].health);
    printf("Attack: %d\n", aliens[index].attack);
}

void attack_city(int city_index, int alien_index) {
    if (aliens[alien_index].attack >= cities[city_index].defense) {
        printf("City %d has been destroyed by Alien %d!\n", city_index + 1, alien_index + 1);
        cities[city_index].population = 0;
    } else {
        printf("City %d has successfully defended against Alien %d.\n", city_index + 1, alien_index + 1);
        aliens[alien_index].health -= cities[city_index].defense;
    }
}

int main() {
    init_cities();
    init_aliens();

    printf("The world as we know it has ended. Aliens have invaded Earth and are attacking our cities.\n");

    int attack_index;
    for (int i = 0; i < num_aliens; i++) {
        attack_index = rand() % num_cities;
        attack_city(attack_index, i);
    }

    return 0;
}