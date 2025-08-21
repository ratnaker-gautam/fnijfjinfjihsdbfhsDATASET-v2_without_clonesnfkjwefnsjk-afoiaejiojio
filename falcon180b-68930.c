//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of sectors
#define MAX_SECTORS 10
// Define the maximum number of planets in a sector
#define MAX_PLANETS 5

// Define the structure for a planet
typedef struct {
    char name[50];
    int resources;
} Planet;

// Define the structure for a sector
typedef struct {
    Planet planets[MAX_PLANETS];
} Sector;

// Define the structure for the galaxy
typedef struct {
    Sector sectors[MAX_SECTORS];
} Galaxy;

// Function to generate a random name for a planet
void generatePlanetName(char *name) {
    int i;
    for (i = 0; i < strlen(name); i++) {
        name[i] = rand() % 26 + 'a';
    }
    name[strlen(name)] = '\0';
}

// Function to generate a random resource amount for a planet
int generatePlanetResources() {
    return rand() % 100;
}

// Function to generate a random sector
void generateSector(Sector *sector) {
    int i;
    for (i = 0; i < MAX_PLANETS; i++) {
        generatePlanetName(sector->planets[i].name);
        sector->planets[i].resources = generatePlanetResources();
    }
}

// Function to generate a random galaxy
void generateGalaxy(Galaxy *galaxy) {
    int i;
    for (i = 0; i < MAX_SECTORS; i++) {
        generateSector(&galaxy->sectors[i]);
    }
}

// Function to print the galaxy
void printGalaxy(Galaxy *galaxy) {
    int i, j;
    for (i = 0; i < MAX_SECTORS; i++) {
        printf("Sector %d:\n", i + 1);
        for (j = 0; j < MAX_PLANETS; j++) {
            printf("- %s (%d resources)\n", galaxy->sectors[i].planets[j].name, galaxy->sectors[i].planets[j].resources);
        }
    }
}

int main() {
    srand(time(NULL));
    Galaxy galaxy;
    generateGalaxy(&galaxy);
    printGalaxy(&galaxy);
    return 0;
}