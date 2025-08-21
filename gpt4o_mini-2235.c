//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_PLANETS 5
#define MAX_CREATURES 3
#define MAX_WEAPONS 5

typedef struct {
    char name[30];
    char description[100];
    int power;
} Weapon;

typedef struct {
    char name[30];
    char description[100];
    int intelligence;
} Creature;

typedef struct {
    char name[30];
    char description[100];
    Weapon weapons[MAX_WEAPONS];
    Creature creatures[MAX_CREATURES];
} Planet;

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Zyphor");
    strcpy(planets[0].description, "A swirling mass of gaseous neon.");
    
    strcpy(planets[1].name, "Therax");
    strcpy(planets[1].description, "An icy world cloaked in darkness.");
    
    strcpy(planets[2].name, "Glintar");
    strcpy(planets[2].description, "A jewel-encrusted planet with vibrant flora.");
    
    strcpy(planets[3].name, "Vortexia");
    strcpy(planets[3].description, "Where time and space warp and twist.");
    
    strcpy(planets[4].name, "Cindralis");
    strcpy(planets[4].description, "A fire-ravaged planet of molten rock.");
}

void initializeWeapons(Planet *planet) {
    if (strcmp(planet->name, "Zyphor") == 0) {
        strcpy(planet->weapons[0].name, "Plasma Blaster");
        strcpy(planet->weapons[0].description, "Uses plasma to disintegrate enemy shields.");
        planet->weapons[0].power = 50;

        strcpy(planet->weapons[1].name, "Ion Cannon");
        strcpy(planet->weapons[1].description, "A highly charged beam of ion energy.");
        planet->weapons[1].power = 70;

        strcpy(planet->weapons[2].name, "Neutron Grenade");
        strcpy(planet->weapons[2].description, "Explodes with a burst of neutron energy.");
        planet->weapons[2].power = 90;
    }

    // ... Initialize weapons for other planets similarly.
}

void initializeCreatures(Planet *planet) {
    if (strcmp(planet->name, "Therax") == 0) {
        strcpy(planet->creatures[0].name, "Frost Serpent");
        strcpy(planet->creatures[0].description, "Slithering through the ice, masters of camouflage.");
        planet->creatures[0].intelligence = 80;

        strcpy(planet->creatures[1].name, "Shadow Wraith");
        strcpy(planet->creatures[1].description, "A ghostly entity, unseen until it's too late.");
        planet->creatures[1].intelligence = 100;

        strcpy(planet->creatures[2].name, "Crystal Guardian");
        strcpy(planet->creatures[2].description, "Made entirely of frozen light, a sentinel of ice.");
        planet->creatures[2].intelligence = 60;
    }

    // ... Initialize creatures for other planets similarly.
}

void displayPlanet(const Planet *planet) {
    printf("Welcome to %s!\n", planet->name);
    printf("Description: %s\n\n", planet->description);
    printf("Weapons Available:\n");
    for (int i = 0; i < MAX_WEAPONS; i++) {
        if (strlen(planet->weapons[i].name) > 0) {
            printf("  %s: %s (Power: %d)\n", planet->weapons[i].name, planet->weapons[i].description, planet->weapons[i].power);
        }
    }
    
    printf("\nCreatures Residing:\n");
    for (int i = 0; i < MAX_CREATURES; i++) {
        if (strlen(planet->creatures[i].name) > 0) {
            printf("  %s: %s (Intelligence: %d)\n", planet->creatures[i].name, planet->creatures[i].description, planet->creatures[i].intelligence);
        }
    }
}

int main() {
    srand(time(NULL));
    Planet planets[MAX_PLANETS];
    initializePlanets(planets);
    
    for(int i = 0; i < MAX_PLANETS; i++) {
        initializeWeapons(&planets[i]);
        initializeCreatures(&planets[i]);
    }

    printf("Intergalactic Space Adventure Begins...\n");
    sleep(1);

    for (int i = 0; i < MAX_PLANETS; i++) {
        displayPlanet(&planets[i]);
        printf("\n--- Journeying to the next planet... ---\n");
        sleep(2);
    }

    printf("You've visited all the planets! Adventure awaits!\n");
    return 0;
}