//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_ASTRONAUTS 3
#define MAX_GALAXIES 2

typedef struct {
    char name[30];
    int distance; // distance from Earth in light years
    int aliens; // number of aliens on planet
} Planet;

typedef struct {
    char name[30];
    int bravery; // bravery score from 1 to 10
    int snacks; // number of snacks carried
} Astronaut;

Planet planets[MAX_PLANETS];
Astronaut astronauts[MAX_ASTRONAUTS];
char galaxies[MAX_GALAXIES][30] = {"Andromeda", "Milky Way"};

void initializePlanets() {
    for (int i = 0; i < MAX_PLANETS; i++) {
        snprintf(planets[i].name, 30, "Planet %d", i + 1);
        planets[i].distance = rand() % 100 + 1; // Random distance from 1 to 100 light years
        planets[i].aliens = rand() % 20 + 1; // Random number of aliens from 1 to 20
    }
}

void initializeAstronauts() {
    for (int i = 0; i < MAX_ASTRONAUTS; i++) {
        snprintf(astronauts[i].name, 30, "Astro %d", i + 1);
        astronauts[i].bravery = rand() % 10 + 1; // Random bravery score from 1 to 10
        astronauts[i].snacks = rand() % 10 + 1; // Random number of snacks from 1 to 10
    }
}

void visitPlanet(Astronaut *astro, Planet *planet) {
    printf("%s is visiting %s, which is %d light years away!\n", astro->name, planet->name, planet->distance);
    
    if (astro->bravery > 5) {
        if (planet->aliens > 10) {
            printf("Oh no! %s has encountered %d aliens! Yikes!\n", astro->name, planet->aliens);
            if (astro->snacks > 0) {
                printf("But wait! %s offers snacks to the aliens...\n", astro->name);
                printf("Aliens love %d snacks! A peaceful resolution! Phew!\n", astro->snacks);
            } else {
                printf("Ahhh! %s has no snacks! Run away!!!\n", astro->name);
            }
        } else {
            printf("%s meets friendly aliens! Hooray! Let's sing intergalactic karaoke together!\n", astro->name);
        }
    } else {
        printf("%s's bravery isn't high enough... running away screaming!\n", astro->name);
    }
}

int main() {
    srand(time(NULL));
    
    printf("Welcome to the Galactic Adventure!\n");
    
    initializePlanets();
    initializeAstronauts();

    printf("Today's galaxies to explore:\n");
    for (int i = 0; i < MAX_GALAXIES; i++) {
        printf("- %s\n", galaxies[i]);
    }

    for (int i = 0; i < MAX_ASTRONAUTS; i++) {
        for (int j = 0; j < MAX_PLANETS; j++) {
            visitPlanet(&astronauts[i], &planets[j]);
            printf("\n");
        }
    }
    
    printf("Adventure complete! Time to return to Earth!\n");
    return 0;
}