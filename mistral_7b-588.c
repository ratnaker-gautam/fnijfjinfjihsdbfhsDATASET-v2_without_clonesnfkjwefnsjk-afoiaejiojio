//MISTRAL-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_CIVILIZATIONS 5
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    double x, y, z;
    int resources;
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int technology_level;
} Civilization;

typedef struct {
    Planet planets[MAX_PLANETS];
    Civilization civilizations[MAX_CIVILIZATIONS];
    int num_planets, num_civilizations;
} Universe;

void generate_universe(Universe* universe) {
    srand(time(NULL));

    universe->num_planets = 0;
    universe->num_civilizations = 0;

    for (int i = 0; i < MAX_PLANETS && universe->num_planets < MAX_PLANETS; i++) {
        Planet p;
        strcpy(p.name, "Planet");
        p.x = (double) rand() / RAND_MAX * 100.0;
        p.y = (double) rand() / RAND_MAX * 100.0;
        p.z = (double) rand() / RAND_MAX * 100.0;
        p.resources = (int) (100.0 * (1.0 + (double) rand() / RAND_MAX));
        universe->planets[universe->num_planets++] = p;
    }

    for (int i = 0; i < MAX_CIVILIZATIONS && universe->num_civilizations < MAX_CIVILIZATIONS; i++) {
        Civilization c;
        strcpy(c.name, "Civilization");
        c.technology_level = (int) (1 + (double) rand() / RAND_MAX * 10.0);
        universe->civilizations[universe->num_civilizations++] = c;
    }
}

void print_universe(Universe universe) {
    printf("--- UNIVERSE STATS ---\n");
    printf("Number of planets: %d\n", universe.num_planets);
    printf("Number of civilizations: %d\n", universe.num_civilizations);

    printf("\n--- PLANETS ---\n");
    for (int i = 0; i < universe.num_planets; i++) {
        Planet p = universe.planets[i];
        printf("%s (%lf, %lf, %lf) - Resources: %d\n", p.name, p.x, p.y, p.z, p.resources);
    }

    printf("\n--- CIVILIZATIONS ---\n");
    for (int i = 0; i < universe.num_civilizations; i++) {
        Civilization c = universe.civilizations[i];
        printf("%s - Technology level: %d\n", c.name, c.technology_level);
    }
}

int main() {
    Universe universe;
    generate_universe(&universe);
    print_universe(universe);

    return 0;
}