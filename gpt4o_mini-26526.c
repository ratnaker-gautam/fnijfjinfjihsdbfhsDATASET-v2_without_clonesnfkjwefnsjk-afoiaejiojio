//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10

typedef struct {
    char name[50];
    float distance; // Distance from Earth in light-years
    char atmosphere[100];
} Planet;

typedef struct {
    char captain[50];
    char shipName[50];
    Planet currentPlanet;
} Spaceship;

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Elysium");
    planets[0].distance = 4.37;
    strcpy(planets[0].atmosphere, "Breathable, Exotic Flora");

    strcpy(planets[1].name, "Aurum");
    planets[1].distance = 6.45;
    strcpy(planets[1].atmosphere, "Oxygen-rich, Divine Landscapes");

    strcpy(planets[2].name, "Zeroth");
    planets[2].distance = 5.75;
    strcpy(planets[2].atmosphere, "Dense Fog, Mystifying Hues");

    // More planets can be added to create an adventure world
}

void printWelcomeMessage(Spaceship spaceship) {
    printf("Ahoy, Captain %s aboard the starship %s!\n", spaceship.captain, spaceship.shipName);
    printf("Prepare for a delightful adventure through the cosmos.\n\n");
}

void printPlanetDetails(Planet planet) {
    printf("You have arrived at the beautiful planet: %s.\n", planet.name);
    printf("Distance from Earth: %.2f light-years\n", planet.distance);
    printf("Atmosphere: %s\n", planet.atmosphere);
    printf("As you step onto its surface, feel the romance of the universe embrace you.\n");
}

void travel(Spaceship *spaceship, Planet destination) {
    printf("Setting course for %s, navigating through the bright stars...\n", destination.name);
    printf("A moment passes, the stars swirl around, and finally...\n");
    spaceship->currentPlanet = destination;
}

int main() {
    Spaceship spaceship;
    Planet planets[MAX_PLANETS];

    // Initialize the spaceship details
    strcpy(spaceship.captain, "Elysia");
    strcpy(spaceship.shipName, "Stellar Heart");

    // Initialize the planets
    initializePlanets(planets);

    // Print the welcome message
    printWelcomeMessage(spaceship);

    // Travel through the cosmos
    for (int i = 0; i < 3; i++) {
        travel(&spaceship, planets[i]);
        printPlanetDetails(spaceship.currentPlanet);

        if (i == 0) {
            printf("On Elysium, you find a shimmering lake filled with starlight.\n");
            printf("You share a moment of peace, hearts entwined under its glow.\n\n");
        } else if (i == 1) {
            printf("On Aurum, golden fields dance in the gentle breeze.\n");
            printf("You wander hand in hand, feeling the warmth of the sun and each other's souls.\n\n");
        } else {
            printf("On Zeroth, the air is thick with mystery and allure.\n");
            printf("The fog wraps around you as you discover secrets shared in whispered breaths.\n\n");
        }
    }

    // Final message upon return
    printf("As your adventure comes to a close, you glance back at the stars,\n");
    printf("knowing that each twinkle echoes the love you found in the universe.\n");
    printf("Until next time, Captain %s, may your journey be filled with light!\n", spaceship.captain);

    return 0;
}