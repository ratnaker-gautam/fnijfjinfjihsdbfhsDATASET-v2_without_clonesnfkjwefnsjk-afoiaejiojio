//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MOONS 5
#define MAX_CITIES 10
#define ALIEN_VISIT_BASE 10

typedef struct {
    char name[20];
    float population;
} City;

typedef struct {
    char name[20];
    float probability;
} Moon;

City cities[MAX_CITIES];
Moon moons[MAX_MOONS];

void initCities() {
    for(int i = 0; i < MAX_CITIES; i++) {
        snprintf(cities[i].name, sizeof(cities[i].name), "City_%d", i+1);
        cities[i].population = (rand() % 100000) + 10000; // Random population between 10,000 and 110,000
    }
}

void initMoons() {
    const char *moon_names[MAX_MOONS] = {"Zyphor", "Glintar", "Troglon", "Frygar", "Xylar"};
    for(int i = 0; i < MAX_MOONS; i++) {
        snprintf(moons[i].name, sizeof(moons[i].name), "%s", moon_names[i]);
        moons[i].probability = ((rand() % 100) / 100.0) * 10; // Random probability of 0.0 to 10.0%
    }
}

float calculateAlienProbability(City city, Moon moon) {
    float city_factor = city.population / 100000; // Normal normalized by population
    float moon_factor = moon.probability / 10; // Normalize probability
    return ALIEN_VISIT_BASE * city_factor * moon_factor;
}

void displayResults() {
    printf("\n--- Alien Invasion Probability Report ---\n\n");
    for (int i = 0; i < MAX_CITIES; i++) {
        for (int j = 0; j < MAX_MOONS; j++) {
            float probability = calculateAlienProbability(cities[i], moons[j]);
            printf("City: %s on Moon: %s has an invasion probability of %.2f%%\n",
                   cities[i].name, moons[j].name, probability);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initCities();
    initMoons();

    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("Calculating probability based on city populations and moon alignments...\n\n");
    
    displayResults();
    
    printf("Remember, these are just probabilities... Be vigilant!\n");
    return 0;
}