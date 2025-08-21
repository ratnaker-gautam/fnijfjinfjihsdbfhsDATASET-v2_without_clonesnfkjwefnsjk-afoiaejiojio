//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 100
#define MAX_SHIPS 10
#define MAX_ITEMS 100

typedef struct {
    char name[32];
    int x;
    int y;
    int radius;
    int type; // 0 = rocky, 1 = gas giant, 2 = star
} planet;

typedef struct {
    char name[32];
    int x;
    int y;
    int speed;
    int range;
    int weapons;
    int shields;
    int cargo;
} ship;

typedef struct {
    char name[32];
    int weight;
    int value;
    int type; // 0 = mineral, 1 = technology, 2 = artifact
} item;

planet planets[MAX_PLANETS];
ship ships[MAX_SHIPS];
item items[MAX_ITEMS];

int num_planets = 0;
int num_ships = 0;
int num_items = 0;

void generate_universe() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        // Generate a random name
        sprintf(planets[i].name, "Planet %d", i);

        // Generate a random position
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;

        // Generate a random radius
        planets[i].radius = rand() % 100 + 10;

        // Generate a random type
        planets[i].type = rand() % 3;

        // Increment the number of planets
        num_planets++;
    }

    // Generate ships
    for (int i = 0; i < MAX_SHIPS; i++) {
        // Generate a random name
        sprintf(ships[i].name, "Ship %d", i);

        // Generate a random position
        ships[i].x = rand() % 1000;
        ships[i].y = rand() % 1000;

        // Generate a random speed
        ships[i].speed = rand() % 100 + 10;

        // Generate a random range
        ships[i].range = rand() % 100 + 10;

        // Generate a random weapons
        ships[i].weapons = rand() % 100 + 10;

        // Generate a random shields
        ships[i].shields = rand() % 100 + 10;

        // Generate a random cargo
        ships[i].cargo = rand() % 100 + 10;

        // Increment the number of ships
        num_ships++;
    }

    // Generate items
    for (int i = 0; i < MAX_ITEMS; i++) {
        // Generate a random name
        sprintf(items[i].name, "Item %d", i);

        // Generate a random weight
        items[i].weight = rand() % 100 + 10;

        // Generate a random value
        items[i].value = rand() % 1000 + 100;

        // Generate a random type
        items[i].type = rand() % 3;

        // Increment the number of items
        num_items++;
    }
}

void print_universe() {
    // Print the planets
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d:\n", i);
        printf("  Name: %s\n", planets[i].name);
        printf("  Position: (%d, %d)\n", planets[i].x, planets[i].y);
        printf("  Radius: %d\n", planets[i].radius);
        printf("  Type: %d\n", planets[i].type);
    }

    // Print the ships
    for (int i = 0; i < num_ships; i++) {
        printf("Ship %d:\n", i);
        printf("  Name: %s\n", ships[i].name);
        printf("  Position: (%d, %d)\n", ships[i].x, ships[i].y);
        printf("  Speed: %d\n", ships[i].speed);
        printf("  Range: %d\n", ships[i].range);
        printf("  Weapons: %d\n", ships[i].weapons);
        printf("  Shields: %d\n", ships[i].shields);
        printf("  Cargo: %d\n", ships[i].cargo);
    }

    // Print the items
    for (int i = 0; i < num_items; i++) {
        printf("Item %d:\n", i);
        printf("  Name: %s\n", items[i].name);
        printf("  Weight: %d\n", items[i].weight);
        printf("  Value: %d\n", items[i].value);
        printf("  Type: %d\n", items[i].type);
    }
}

int main() {
    // Generate the universe
    generate_universe();

    // Print the universe
    print_universe();

    return 0;
}