//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PLANETS 8
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    float distanceFromSun; // in million km
    float radius;          // in km
    float mass;           // in kg
    char interestingFact[100];
} Planet;

void displayPlanetInfo(Planet planet) {
    printf("Planet: %s\n", planet.name);
    printf("Distance from Sun: %.2f million km\n", planet.distanceFromSun);
    printf("Radius: %.2f km\n", planet.radius);
    printf("Mass: %.2e kg\n", planet.mass);
    printf("Interesting Fact: %s\n", planet.interestingFact);
    printf("----------------------------------------------------\n");
}

void initializePlanets(Planet planets[]) {
    // Initializing planets with data
    strcpy(planets[0].name, "Mercury");
    planets[0].distanceFromSun = 57.91;
    planets[0].radius = 2439.7;
    planets[0].mass = 3.30e23;
    strcpy(planets[0].interestingFact, "Mercury has no atmosphere!");

    strcpy(planets[1].name, "Venus");
    planets[1].distanceFromSun = 108.2;
    planets[1].radius = 6051.8;
    planets[1].mass = 4.87e24;
    strcpy(planets[1].interestingFact, "Venus rotates backward compared to other planets.");

    strcpy(planets[2].name, "Earth");
    planets[2].distanceFromSun = 149.6;
    planets[2].radius = 6371.0;
    planets[2].mass = 5.97e24;
    strcpy(planets[2].interestingFact, "Earth is the only planet known to support life.");

    strcpy(planets[3].name, "Mars");
    planets[3].distanceFromSun = 227.9;
    planets[3].radius = 3389.5;
    planets[3].mass = 6.42e23;
    strcpy(planets[3].interestingFact, "Mars is home to the tallest volcano in the solar system.");

    strcpy(planets[4].name, "Jupiter");
    planets[4].distanceFromSun = 778.5;
    planets[4].radius = 69911.0;
    planets[4].mass = 1.90e27;
    strcpy(planets[4].interestingFact, "Jupiter has a Great Red Spot, a giant storm.");

    strcpy(planets[5].name, "Saturn");
    planets[5].distanceFromSun = 1426.0;
    planets[5].radius = 58232.0;
    planets[5].mass = 5.68e26;
    strcpy(planets[5].interestingFact, "Saturn is famous for its beautiful rings.");

    strcpy(planets[6].name, "Uranus");
    planets[6].distanceFromSun = 2871.0;
    planets[6].radius = 25362.0;
    planets[6].mass = 8.68e25;
    strcpy(planets[6].interestingFact, "Uranus rotates on its side, an unusual tilt.");

    strcpy(planets[7].name, "Neptune");
    planets[7].distanceFromSun = 4497.1;
    planets[7].radius = 24622.0;
    planets[7].mass = 1.02e26;
    strcpy(planets[7].interestingFact, "Neptune has the strongest winds in the solar system.");
}

int main() {
    Planet planets[MAX_PLANETS];
    initializePlanets(planets);
    
    printf("Welcome to the Solar System Simulation!\n");
    printf("----------------------------------------------------\n");

    for (int i = 0; i < MAX_PLANETS; i++) {
        displayPlanetInfo(planets[i]);
    }

    printf("Thank you for exploring the Solar System with us!\n");
    return 0;
}