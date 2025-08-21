//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_MOONS 3

typedef struct {
    char name[20];
    float distance; // Distance from the spaceship
    float size; // Size of the planet
    int moons; // Number of moons
} Planet;

typedef struct {
    char name[20];
    float size; // Size of the moon
} Moon;

void generatePlanets(Planet *planets, int count) {
    const char *planetNames[] = {
        "Zebulon", "Galactica", "Aether", "Nebulon", "Chronos"
    };
    
    for (int i = 0; i < count; i++) {
        strcpy(planets[i].name, planetNames[i]);
        planets[i].distance = rand() % 100 + 1; // 1 to 100 light years
        planets[i].size = (rand() % 1000 + 500) / 10.0; // 50 to 150 m km
        planets[i].moons = rand() % (MAX_MOONS + 1); // 0 to MAX_MOONS
    }
}

void generateMoons(Moon *moons, int count) {
    const char *moonNames[] = {
        "Luna", "Phobos", "Deimos", "Titan", "Europa", "Ganymede"
    };
    
    for (int i = 0; i < count; i++) {
        strcpy(moons[i].name, moonNames[rand() % 6]);
        moons[i].size = (rand() % 500 + 100) / 10.0; // 10 to 60 km
    }
}

void displayPlanetInfo(Planet *planet) {
    printf("Planet: %s\n", planet->name);
    printf("Distance: %.2f light years\n", planet->distance);
    printf("Size: %.2f km\n", planet->size);
    printf("Number of Moons: %d\n", planet->moons);
}

void displayMoonInfo(Moon *moons, int moonCount) {
    for (int j = 0; j < moonCount; j++) {
        printf("  Moon: %s (Size: %.2f km)\n", moons[j].name, moons[j].size);
    }
}

void spaceAdventure() {
    Planet planets[MAX_PLANETS];
    srand(time(NULL));

    generatePlanets(planets, MAX_PLANETS);

    printf("=== Welcome to the Galactic Explorer ===\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        displayPlanetInfo(&planets[i]);
        
        Moon moons[MAX_MOONS];
        generateMoons(moons, planets[i].moons);
        
        if (planets[i].moons > 0) {
            displayMoonInfo(moons, planets[i].moons);
        } else {
            printf("  No moons orbiting this planet.\n");
        }
        printf("-------------------------------------\n");
    }
    
    printf("Thank you for exploring the cosmos!\n");
}

int main() {
    spaceAdventure();
    return 0;
}