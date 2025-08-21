//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_SHIPS 10
#define MAX_CARGO 10

typedef struct {
    char name[32];
    int x, y, z;
    int population;
    int resources;
} planet;

typedef struct {
    char name[32];
    int x, y, z;
    int speed;
    int capacity;
    int cargo[MAX_CARGO];
} ship;

typedef struct {
    char name[32];
    int weight;
    int value;
} cargo;

planet planets[MAX_PLANETS];
ship ships[MAX_SHIPS];
cargo cargo_types[MAX_CARGO];

int num_planets = 0;
int num_ships = 0;
int num_cargo = 0;

void generate_universe() {
    srand(time(NULL));

    // Generate planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        sprintf(planets[i].name, "Planet %d", i);
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].z = rand() % 1000;
        planets[i].population = rand() % 1000000;
        planets[i].resources = rand() % 1000000;
        num_planets++;
    }

    // Generate ships
    for (int i = 0; i < MAX_SHIPS; i++) {
        sprintf(ships[i].name, "Ship %d", i);
        ships[i].x = rand() % 1000;
        ships[i].y = rand() % 1000;
        ships[i].z = rand() % 1000;
        ships[i].speed = rand() % 100;
        ships[i].capacity = rand() % 1000;
        num_ships++;
    }

    // Generate cargo
    for (int i = 0; i < MAX_CARGO; i++) {
        sprintf(cargo_types[i].name, "Cargo %d", i);
        cargo_types[i].weight = rand() % 100;
        cargo_types[i].value = rand() % 1000;
        num_cargo++;
    }
}

void print_universe() {
    printf("Planets:\n");
    for (int i = 0; i < num_planets; i++) {
        printf("  %s (%d, %d, %d) - Population: %d, Resources: %d\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].population, planets[i].resources);
    }

    printf("Ships:\n");
    for (int i = 0; i < num_ships; i++) {
        printf("  %s (%d, %d, %d) - Speed: %d, Capacity: %d\n", ships[i].name, ships[i].x, ships[i].y, ships[i].z, ships[i].speed, ships[i].capacity);
    }

    printf("Cargo:\n");
    for (int i = 0; i < num_cargo; i++) {
        printf("  %s - Weight: %d, Value: %d\n", cargo_types[i].name, cargo_types[i].weight, cargo_types[i].value);
    }
}

int main() {
    generate_universe();
    print_universe();
    return 0;
}