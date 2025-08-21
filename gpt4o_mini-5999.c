//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPACESHIPS 100
#define DISTANT_PLANET 7.0  // distance in light-years

typedef struct {
    char name[50];
    double speed;          // in light-years per year
    double proximity;      // proximity to Earth in light-years
} Spaceship;

typedef struct {
    int numSpaceships;
    Spaceship fleet[MAX_SPACESHIPS];
} AlienFleet;

void initializeFleet(AlienFleet *fleet) {
    fleet->numSpaceships = 0;
    
    // Randomly generating 5 spaceships
    for (int i = 0; i < 5; i++) {
        sprintf(fleet->fleet[i].name, "Alien Ship %d", i + 1);
        fleet->fleet[i].speed = (rand() % 10 + 1) / 2.0; // speed between 0.5 to 5.0 light-years/year
        fleet->fleet[i].proximity = (rand() % 100 + 1) / 10.0; // proximity between 0.1 to 10.0 light-years
        fleet->numSpaceships++;
    }
}

void printFleetDetails(AlienFleet *fleet) {
    printf("Alien Fleet Details:\n");
    for (int i = 0; i < fleet->numSpaceships; i++) {
        printf("Name: %s, Speed: %.2f light-years/year, Proximity: %.2f light-years\n",
               fleet->fleet[i].name,
               fleet->fleet[i].speed,
               fleet->fleet[i].proximity);
    }
}

int calculateInvasionProbability(AlienFleet *fleet) {
    int potentialAttackers = 0;
    for (int i = 0; i < fleet->numSpaceships; i++) {
        double timeToReachEarth = fleet->fleet[i].proximity / fleet->fleet[i].speed;
        if (timeToReachEarth <= DISTANT_PLANET) {
            potentialAttackers++;
        }
    }
    return potentialAttackers;
}

void displayInvasionProbability(int probability) {
    if (probability > 0) {
        printf("\nInvasion is imminent! %d alien ships can reach Earth within 7 years!\n", probability);
    } else {
        printf("\nEarth is safe! No alien ships will reach us within the next 7 years.\n");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    AlienFleet alienFleet;

    initializeFleet(&alienFleet);
    printFleetDetails(&alienFleet);

    int probability = calculateInvasionProbability(&alienFleet);
    displayInvasionProbability(probability);

    return 0;
}