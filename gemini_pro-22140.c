//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_SHIPS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int x;
    int y;
    int size;
    int population;
    int resources;
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int x;
    int y;
    int speed;
    int attack;
    int defense;
    int cargo;
} Ship;

Planet planets[MAX_PLANETS];
Ship ships[MAX_SHIPS];

int num_planets = 0;
int num_ships = 0;

void generate_planets() {
    srand(time(NULL));

    for (int i = 0; i < MAX_PLANETS; i++) {
        strcpy(planets[i].name, "Planet");
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].size = rand() % 100;
        planets[i].population = rand() % 100000;
        planets[i].resources = rand() % 100000;
    }

    num_planets = MAX_PLANETS;
}

void generate_ships() {
    srand(time(NULL));

    for (int i = 0; i < MAX_SHIPS; i++) {
        strcpy(ships[i].name, "Ship");
        ships[i].x = rand() % 1000;
        ships[i].y = rand() % 1000;
        ships[i].speed = rand() % 100;
        ships[i].attack = rand() % 100;
        ships[i].defense = rand() % 100;
        ships[i].cargo = rand() % 1000;
    }

    num_ships = MAX_SHIPS;
}

void print_planets() {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %s\n", planets[i].name);
        printf("x: %d, y: %d\n", planets[i].x, planets[i].y);
        printf("Size: %d\n", planets[i].size);
        printf("Population: %d\n", planets[i].population);
        printf("Resources: %d\n", planets[i].resources);
        printf("\n");
    }
}

void print_ships() {
    for (int i = 0; i < num_ships; i++) {
        printf("Ship %s\n", ships[i].name);
        printf("x: %d, y: %d\n", ships[i].x, ships[i].y);
        printf("Speed: %d\n", ships[i].speed);
        printf("Attack: %d\n", ships[i].attack);
        printf("Defense: %d\n", ships[i].defense);
        printf("Cargo: %d\n", ships[i].cargo);
        printf("\n");
    }
}

int main() {
    generate_planets();
    generate_ships();

    print_planets();
    print_ships();

    return 0;
}