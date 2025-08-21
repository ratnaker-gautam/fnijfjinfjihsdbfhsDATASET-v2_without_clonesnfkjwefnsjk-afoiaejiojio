//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_STATIONS 100

typedef struct {
    int x;
    int y;
    int z;
} Point;

typedef struct {
    char *name;
    Point position;
    int size;
    int population;
} Planet;

typedef struct {
    char *name;
    Point position;
    int size;
    int population;
} Station;

Planet planets[MAX_PLANETS];
Station stations[MAX_STATIONS];

int num_planets = 0;
int num_stations = 0;

void generate_planets() {
    srand(time(NULL));

    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].name = malloc(16);
        sprintf(planets[i].name, "Planet %d", i);

        planets[i].position.x = rand() % 1000;
        planets[i].position.y = rand() % 1000;
        planets[i].position.z = rand() % 1000;

        planets[i].size = rand() % 100 + 1;
        planets[i].population = rand() % 1000000 + 1;
    }

    num_planets = MAX_PLANETS;
}

void generate_stations() {
    srand(time(NULL));

    for (int i = 0; i < MAX_STATIONS; i++) {
        stations[i].name = malloc(16);
        sprintf(stations[i].name, "Station %d", i);

        stations[i].position.x = rand() % 1000;
        stations[i].position.y = rand() % 1000;
        stations[i].position.z = rand() % 1000;

        stations[i].size = rand() % 100 + 1;
        stations[i].population = rand() % 100000 + 1;
    }

    num_stations = MAX_STATIONS;
}

void print_planets() {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %s:\n", planets[i].name);
        printf("  Position: (%d, %d, %d)\n", planets[i].position.x, planets[i].position.y, planets[i].position.z);
        printf("  Size: %d\n", planets[i].size);
        printf("  Population: %d\n", planets[i].population);
        printf("\n");
    }
}

void print_stations() {
    for (int i = 0; i < num_stations; i++) {
        printf("Station %s:\n", stations[i].name);
        printf("  Position: (%d, %d, %d)\n", stations[i].position.x, stations[i].position.y, stations[i].position.z);
        printf("  Size: %d\n", stations[i].size);
        printf("  Population: %d\n", stations[i].population);
        printf("\n");
    }
}

int main() {
    generate_planets();
    generate_stations();

    print_planets();
    print_stations();

    return 0;
}