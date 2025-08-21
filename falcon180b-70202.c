//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define MAX_PLANETS 1000
#define MAX_ALIEN_RACES 100
#define MAX_TECHNOLOGY_LEVELS 10
#define MAX_DISTANCE_FROM_EARTH 100

typedef struct {
    char name[50];
    int technologyLevel;
} AlienRace;

typedef struct {
    int distanceFromEarth;
    int numberOfAlienRaces;
} Planet;

void initializePlanets(Planet* planets) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].distanceFromEarth = rand() % MAX_DISTANCE_FROM_EARTH;
        planets[i].numberOfAlienRaces = rand() % MAX_ALIEN_RACES;
    }
}

void initializeAlienRaces(AlienRace* alienRaces) {
    for (int i = 0; i < MAX_ALIEN_RACES; i++) {
        sprintf(alienRaces[i].name, "Alien Race %d", i);
        alienRaces[i].technologyLevel = rand() % MAX_TECHNOLOGY_LEVELS;
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    AlienRace alienRaces[MAX_ALIEN_RACES];

    initializePlanets(planets);
    initializeAlienRaces(alienRaces);

    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("We have detected %d planets within %d light years of Earth.\n", MAX_PLANETS, MAX_DISTANCE_FROM_EARTH);
    printf("Each planet has %d alien races.\n", MAX_ALIEN_RACES);

    int totalTechnologyLevels = 0;
    int highestTechnologyLevel = 0;

    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet %d:\n", i);
        for (int j = 0; j < planets[i].numberOfAlienRaces; j++) {
            printf("- Alien Race %s with technology level %d\n", alienRaces[j].name, alienRaces[j].technologyLevel);
            totalTechnologyLevels += alienRaces[j].technologyLevel;
            if (alienRaces[j].technologyLevel > highestTechnologyLevel) {
                highestTechnologyLevel = alienRaces[j].technologyLevel;
            }
        }
    }

    int averageTechnologyLevel = totalTechnologyLevels / (MAX_PLANETS * MAX_ALIEN_RACES);
    printf("The average technology level of the alien races is %d.\n", averageTechnologyLevel);
    printf("The highest technology level detected is %d.\n", highestTechnologyLevel);

    return 0;
}