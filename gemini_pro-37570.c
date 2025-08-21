//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_STATIONS 100
#define MAX_SHIPS 100

typedef struct {
    char name[32];
    int size;
    int population;
    int resources;
} planet_t;

typedef struct {
    char name[32];
    int size;
    int population;
    int resources;
    int shipyard;
} station_t;

typedef struct {
    char name[32];
    int size;
    int speed;
    int range;
    int cargo;
} ship_t;

planet_t planets[MAX_PLANETS];
station_t stations[MAX_STATIONS];
ship_t ships[MAX_SHIPS];

int num_planets = 0;
int num_stations = 0;
int num_ships = 0;

void generate_universe() {
    int i;

    // Generate planets
    for (i = 0; i < MAX_PLANETS; i++) {
        sprintf(planets[i].name, "Planet %d", i);
        planets[i].size = rand() % 100 + 1;
        planets[i].population = rand() % 1000 + 1;
        planets[i].resources = rand() % 1000 + 1;
    }

    // Generate stations
    for (i = 0; i < MAX_STATIONS; i++) {
        sprintf(stations[i].name, "Station %d", i);
        stations[i].size = rand() % 50 + 1;
        stations[i].population = rand() % 500 + 1;
        stations[i].resources = rand() % 500 + 1;
        stations[i].shipyard = rand() % 2;
    }

    // Generate ships
    for (i = 0; i < MAX_SHIPS; i++) {
        sprintf(ships[i].name, "Ship %d", i);
        ships[i].size = rand() % 20 + 1;
        ships[i].speed = rand() % 10 + 1;
        ships[i].range = rand() % 20 + 1;
        ships[i].cargo = rand() % 10 + 1;
    }

    num_planets = MAX_PLANETS;
    num_stations = MAX_STATIONS;
    num_ships = MAX_SHIPS;
}

int main() {
    int i;

    srand(time(NULL));

    generate_universe();

    // Print the universe
    printf("Planets:\n");
    for (i = 0; i < num_planets; i++) {
        printf("  %s (%d, %d, %d)\n", planets[i].name, planets[i].size, planets[i].population, planets[i].resources);
    }

    printf("Stations:\n");
    for (i = 0; i < num_stations; i++) {
        printf("  %s (%d, %d, %d, %d)\n", stations[i].name, stations[i].size, stations[i].population, stations[i].resources, stations[i].shipyard);
    }

    printf("Ships:\n");
    for (i = 0; i < num_ships; i++) {
        printf("  %s (%d, %d, %d, %d)\n", ships[i].name, ships[i].size, ships[i].speed, ships[i].range, ships[i].cargo);
    }

    return 0;
}