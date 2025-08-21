//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_STATIONS 10
#define MAX_SHIPS 5

typedef struct {
    char name[32];
    int x, y, z;
    int population;
    int resources;
} Planet;

typedef struct {
    char name[32];
    int x, y, z;
    int trade_goods;
} Station;

typedef struct {
    char name[32];
    int x, y, z;
    int speed;
    int cargo_capacity;
} Ship;

Planet planets[MAX_PLANETS];
Station stations[MAX_STATIONS];
Ship ships[MAX_SHIPS];

int num_planets = 0;
int num_stations = 0;
int num_ships = 0;

void generate_galaxy() {
    srand(time(NULL));

    for (int i = 0; i < MAX_PLANETS; i++) {
        sprintf(planets[i].name, "Planet %d", i);
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].z = rand() % 1000;
        planets[i].population = rand() % 10000;
        planets[i].resources = rand() % 1000;
    }

    for (int i = 0; i < MAX_STATIONS; i++) {
        sprintf(stations[i].name, "Station %d", i);
        stations[i].x = rand() % 1000;
        stations[i].y = rand() % 1000;
        stations[i].z = rand() % 1000;
        stations[i].trade_goods = rand() % 1000;
    }

    for (int i = 0; i < MAX_SHIPS; i++) {
        sprintf(ships[i].name, "Ship %d", i);
        ships[i].x = rand() % 1000;
        ships[i].y = rand() % 1000;
        ships[i].z = rand() % 1000;
        ships[i].speed = rand() % 100;
        ships[i].cargo_capacity = rand() % 1000;
    }

    num_planets = MAX_PLANETS;
    num_stations = MAX_STATIONS;
    num_ships = MAX_SHIPS;
}

int main() {
    generate_galaxy();

    // Print out the galaxy
    for (int i = 0; i < num_planets; i++) {
        printf("Planet: %s\n", planets[i].name);
        printf(" - Position: (%d, %d, %d)\n", planets[i].x, planets[i].y, planets[i].z);
        printf(" - Population: %d\n", planets[i].population);
        printf(" - Resources: %d\n", planets[i].resources);
        printf("\n");
    }

    for (int i = 0; i < num_stations; i++) {
        printf("Station: %s\n", stations[i].name);
        printf(" - Position: (%d, %d, %d)\n", stations[i].x, stations[i].y, stations[i].z);
        printf(" - Trade goods: %d\n", stations[i].trade_goods);
        printf("\n");
    }

    for (int i = 0; i < num_ships; i++) {
        printf("Ship: %s\n", ships[i].name);
        printf(" - Position: (%d, %d, %d)\n", ships[i].x, ships[i].y, ships[i].z);
        printf(" - Speed: %d\n", ships[i].speed);
        printf(" - Cargo capacity: %d\n", ships[i].cargo_capacity);
        printf("\n");
    }

    return 0;
}