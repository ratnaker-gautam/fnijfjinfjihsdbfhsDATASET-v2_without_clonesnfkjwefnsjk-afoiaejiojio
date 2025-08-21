//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_SHIPS 10
#define MAX_CARGO 10

typedef struct {
    char *name;
    int x, y;
    int resources;
} planet;

typedef struct {
    char *name;
    int x, y;
    int fuel;
    int cargo[MAX_CARGO];
} ship;

planet planets[MAX_PLANETS];
ship ships[MAX_SHIPS];
int num_planets = 0;
int num_ships = 0;

void generate_planets() {
    srand(time(NULL));
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].name = malloc(16);
        sprintf(planets[i].name, "Planet %d", i);
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].resources = rand() % 100;
        num_planets++;
    }
}

void generate_ships() {
    srand(time(NULL));
    for (int i = 0; i < MAX_SHIPS; i++) {
        ships[i].name = malloc(16);
        sprintf(ships[i].name, "Ship %d", i);
        ships[i].x = rand() % 1000;
        ships[i].y = rand() % 1000;
        ships[i].fuel = rand() % 100;
        for (int j = 0; j < MAX_CARGO; j++) {
            ships[i].cargo[j] = rand() % 100;
        }
        num_ships++;
    }
}

void print_planets() {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %s: (%d, %d), resources: %d\n", planets[i].name, planets[i].x, planets[i].y, planets[i].resources);
    }
}

void print_ships() {
    for (int i = 0; i < num_ships; i++) {
        printf("Ship %s: (%d, %d), fuel: %d, cargo: ", ships[i].name, ships[i].x, ships[i].y, ships[i].fuel);
        for (int j = 0; j < MAX_CARGO; j++) {
            printf("%d ", ships[i].cargo[j]);
        }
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