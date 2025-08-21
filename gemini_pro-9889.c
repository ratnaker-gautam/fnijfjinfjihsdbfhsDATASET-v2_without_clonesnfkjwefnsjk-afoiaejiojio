//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_STARS 100
#define MAX_STATIONS 100
#define MAX_SHIPS 100

typedef struct {
    char name[32];
    int x, y, z;
    int type; // 0=planet, 1=star, 2=station
} celestial_body;

typedef struct {
    char name[32];
    int x, y, z;
    int speed;
    int range;
    int cargo;
} ship;

celestial_body bodies[MAX_PLANETS + MAX_STARS + MAX_STATIONS];
ship ships[MAX_SHIPS];

int num_bodies = 0;
int num_ships = 0;

void generate_universe() {
    srand(time(NULL));

    for (int i = 0; i < MAX_PLANETS; i++) {
        sprintf(bodies[num_bodies].name, "Planet %d", i);
        bodies[num_bodies].x = rand() % 1000;
        bodies[num_bodies].y = rand() % 1000;
        bodies[num_bodies].z = rand() % 1000;
        bodies[num_bodies].type = 0;
        num_bodies++;
    }

    for (int i = 0; i < MAX_STARS; i++) {
        sprintf(bodies[num_bodies].name, "Star %d", i);
        bodies[num_bodies].x = rand() % 1000;
        bodies[num_bodies].y = rand() % 1000;
        bodies[num_bodies].z = rand() % 1000;
        bodies[num_bodies].type = 1;
        num_bodies++;
    }

    for (int i = 0; i < MAX_STATIONS; i++) {
        sprintf(bodies[num_bodies].name, "Station %d", i);
        bodies[num_bodies].x = rand() % 1000;
        bodies[num_bodies].y = rand() % 1000;
        bodies[num_bodies].z = rand() % 1000;
        bodies[num_bodies].type = 2;
        num_bodies++;
    }
}

void generate_ships() {
    srand(time(NULL));

    for (int i = 0; i < MAX_SHIPS; i++) {
        sprintf(ships[num_ships].name, "Ship %d", i);
        ships[num_ships].x = rand() % 1000;
        ships[num_ships].y = rand() % 1000;
        ships[num_ships].z = rand() % 1000;
        ships[num_ships].speed = rand() % 100;
        ships[num_ships].range = rand() % 1000;
        ships[num_ships].cargo = rand() % 100;
        num_ships++;
    }
}

void print_universe() {
    printf("Universe:\n");
    for (int i = 0; i < num_bodies; i++) {
        printf("  %s (%d, %d, %d)\n", bodies[i].name, bodies[i].x, bodies[i].y, bodies[i].z);
    }

    printf("Ships:\n");
    for (int i = 0; i < num_ships; i++) {
        printf("  %s (%d, %d, %d)\n", ships[i].name, ships[i].x, ships[i].y, ships[i].z);
    }
}

int main() {
    generate_universe();
    generate_ships();
    print_universe();

    return 0;
}