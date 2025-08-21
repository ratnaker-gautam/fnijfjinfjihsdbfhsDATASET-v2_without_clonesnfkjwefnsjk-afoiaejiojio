//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_STATIONS 50

typedef struct {
    char *name;
    int x;
    int y;
    int resources;
} Planet;

typedef struct {
    char *name;
    int x;
    int y;
    int fuel;
    int cargo;
} Station;

Planet planets[MAX_PLANETS];
Station stations[MAX_STATIONS];
int numPlanets = 0;
int numStations = 0;

void generateUniverse() {
    int i;

    // Generate planets
    for (i = 0; i < MAX_PLANETS; i++) {
        planets[i].name = malloc(10);
        sprintf(planets[i].name, "Planet %d", i);
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].resources = rand() % 100;
    }

    // Generate stations
    for (i = 0; i < MAX_STATIONS; i++) {
        stations[i].name = malloc(10);
        sprintf(stations[i].name, "Station %d", i);
        stations[i].x = rand() % 1000;
        stations[i].y = rand() % 1000;
        stations[i].fuel = rand() % 100;
        stations[i].cargo = rand() % 100;
    }

    numPlanets = MAX_PLANETS;
    numStations = MAX_STATIONS;
}

void printUniverse() {
    int i;

    printf("Planets:\n");
    for (i = 0; i < numPlanets; i++) {
        printf("  %s (%d, %d)\n", planets[i].name, planets[i].x, planets[i].y);
    }

    printf("Stations:\n");
    for (i = 0; i < numStations; i++) {
        printf("  %s (%d, %d)\n", stations[i].name, stations[i].x, stations[i].y);
    }
}

int main() {
    srand(time(NULL));

    generateUniverse();
    printUniverse();

    return 0;
}