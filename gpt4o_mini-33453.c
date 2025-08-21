//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define ALIEN_THRESHOLD 0.5

typedef struct {
    char name[50];
    double distance; // Distance from Earth in light years
    double probability; // Probability of alien invasion from this planet
} Planet;

void initializePlanets(Planet planets[], int count) {
    const char *planetNames[MAX_PLANETS] = {
        "Mars", "Venus", "Jupiter", "Saturn", 
        "Mercury", "Neptune", "Uranus", "Pluto", 
        "Proxima Centauri b", "Kepler-186f"
    };

    for (int i = 0; i < count; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", planetNames[i]);
        planets[i].distance = (rand() % 100 + 1) / 10.0; // Distance in light years, between 0.1 and 10
        planets[i].probability = (double)(rand() % 1001) / 1000; // Probability between 0.0 and 1.0
    }
}

void printPlanetData(Planet planets[], int count) {
    printf("\nPlanet Invasion Probabilities:\n");
    printf("--------------------------------\n");
    printf("| %-20s | %-10s | %-10s |\n", "Planet Name", "Distance (ly)", "Invasion Probability");
    printf("--------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("| %-20s | %-10.1f | %-10.3f |\n",
            planets[i].name, planets[i].distance, planets[i].probability);
    }
    
    printf("--------------------------------\n");
}

int countInvasionThreats(Planet planets[], int count) {
    int threatCount = 0;
    for (int i = 0; i < count; i++) {
        if (planets[i].probability > ALIEN_THRESHOLD) {
            threatCount++;
        }
    }
    return threatCount;
}

double averageInvasionProbability(Planet planets[], int count) {
    double totalProbability = 0.0;
    for (int i = 0; i < count; i++) {
        totalProbability += planets[i].probability;
    }
    return totalProbability / count;
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Planet planets[MAX_PLANETS];
    initializePlanets(planets, MAX_PLANETS);
    
    printPlanetData(planets, MAX_PLANETS);
    
    int threatCount = countInvasionThreats(planets, MAX_PLANETS);
    double averageProbability = averageInvasionProbability(planets, MAX_PLANETS);

    printf("\nTotal Number of Threats: %d\n", threatCount);
    printf("Average Invasion Probability: %.3f\n", averageProbability);
    
    if (threatCount > 0) {
        printf("Warning: There are potential invasion threats from other planets!\n");
    } else {
        printf("All planets are currently safe from invasion threats.\n");
    }

    return 0;
}