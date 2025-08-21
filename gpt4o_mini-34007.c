//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Planet {
    char name[20];
    float distanceFromSun;  // in million km
    int numMoons;
    struct Planet* moons[10];  // up to 10 moons
} Planet;

void createPlanet(Planet* planet, const char* name, float distance, int numMoons) {
    strcpy(planet->name, name);
    planet->distanceFromSun = distance;
    planet->numMoons = numMoons;

    for (int i = 0; i < numMoons; i++) {
        planet->moons[i] = (Planet*)malloc(sizeof(Planet));
        sprintf(planet->moons[i]->name, "%s Moon %d", name, i + 1);
        planet->moons[i]->distanceFromSun = distance + (i + 1) * 0.1; // just for simulation
        planet->moons[i]->numMoons = 0; // moons have no moons
    }
}

void displayPlanet(Planet* planet, int level) {
    for (int i = 0; i < level; i++) {
        printf("\t");
    }
    printf("Planet: %s, Distance from Sun: %.2f million km, Moons: %d\n",
           planet->name, planet->distanceFromSun, planet->numMoons);
    
    for (int i = 0; i < planet->numMoons; i++) {
        displayPlanet(planet->moons[i], level + 1);
    }
}

void freePlanets(Planet* planet) {
    for (int i = 0; i < planet->numMoons; i++) {
        freePlanets(planet->moons[i]);
        free(planet->moons[i]);
    }
}

int main() {
    Planet sun;
    createPlanet(&sun, "Sun", 0.0, 0);

    Planet mercury;
    createPlanet(&mercury, "Mercury", 57.9, 0);
    
    Planet venus;
    createPlanet(&venus, "Venus", 108.2, 0);
    
    Planet earth;
    createPlanet(&earth, "Earth", 149.6, 1); // Earth has one moon

    Planet moon;
    createPlanet(&moon, "Moon", 0.384, 0);

    earth.moons[0] = &moon;

    Planet mars;
    createPlanet(&mars, "Mars", 227.9, 2); // Mars has two moons

    Planet phobos;
    createPlanet(&phobos, "Phobos", 0.0069, 0);
    mars.moons[0] = &phobos;
    
    Planet deimos;
    createPlanet(&deimos, "Deimos", 0.0235, 0);
    mars.moons[1] = &deimos;

    Planet jupiter;
    createPlanet(&jupiter, "Jupiter", 778.5, 4); // Jupiter has four moons

    // Create some moons for Jupiter
    for (int i = 0; i < 4; i++) {
        createPlanet(jupiter.moons[i], "Jupiter Moon", 778.5 + (i + 1) * 0.1, 0);
    }

    // Display the solar system structure
    printf("Solar System:\n");
    displayPlanet(&sun, 0);
    displayPlanet(&mercury, 1);
    displayPlanet(&venus, 1);
    displayPlanet(&earth, 1);
    displayPlanet(&mars, 1);
    displayPlanet(&jupiter, 1);

    // Free memory allocated for planets
    freePlanets(&earth);
    freePlanets(&mars);
    freePlanets(&jupiter);

    return 0;
}