//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PLANETS 10
#define NAME_SIZE 20
#define MAX_DISTANCE 200

typedef struct {
    char name[NAME_SIZE];
    float distanceFromSun; // in million km
    float speed;           // in km/s
    int orbitPeriod;       // in Earth days
} Planet;

void printPlanetData(const Planet *planet) {
    printf("Planet Name: %s\n", planet->name);
    printf("Distance from the Sun: %.2f million km\n", planet->distanceFromSun);
    printf("Orbital Speed: %.2f km/s\n", planet->speed);
    printf("Orbital Period: %d days\n", planet->orbitPeriod);
    printf("-------------------------\n");
}

void updatePlanetDistance(Planet *planet, int days) {
    float traveledDistance = planet->speed * days;
    float newDistance = planet->distanceFromSun + traveledDistance / 1000000; // Convert to million km
    if (newDistance > MAX_DISTANCE) {
        newDistance = MAX_DISTANCE;
    }
    planet->distanceFromSun = newDistance;
}

int main() {
    Planet planets[MAX_PLANETS] = {
        {"Mercury", 57.91, 47.87, 88},
        {"Venus", 108.2, 35.02, 225},
        {"Earth", 149.6, 29.78, 365},
        {"Mars", 227.9, 24.07, 687},
        {"Jupiter", 778.5, 13.07, 4333},
        {"Saturn", 1427, 9.69, 10759},
        {"Uranus", 2871, 6.81, 30689},
        {"Neptune", 4497.1, 5.43, 60200}
    };

    int planetCount = 8;
    int daysToSimulate = 10; // Simulate 10 days

    printf("Welcome to the Solar System Simulation!\n\n");

    for (int i = 0; i < planetCount; i++) {
        printf("Initializing %s...\n", planets[i].name);
        sleep(1);  // Simulating initialization delay
    }

    printf("All planets are initialized!\n");
    printf("Starting simulation for %d days...\n\n", daysToSimulate);

    for (int day = 1; day <= daysToSimulate; day++) {
        printf("Day %d:\n", day);
        for (int i = 0; i < planetCount; i++) {
            updatePlanetDistance(&planets[i], day);
            printPlanetData(&planets[i]);
        }
        sleep(1);  // Simulating day transition
    }

    printf("Simulation complete! Thank you for exploring the Solar System with us!\n");
    return 0;
}