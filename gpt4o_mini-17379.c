//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 5
#define MAX_SCENARIOS 5
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int distance; // distance from Earth in light years
    int resources; // resources available for exploration
    int danger_level; // danger level of the planet
    char scenario[MAX_SCENARIOS][100]; // scenarios available on the planet
} Planet;

void initialize_planet(Planet *planet, const char *name, int distance, int resources, int danger_level) {
    strncpy(planet->name, name, MAX_NAME_LENGTH);
    planet->distance = distance;
    planet->resources = resources;
    planet->danger_level = danger_level;

    // Initialize scenarios for this planet
    snprintf(planet->scenario[0], 100, "A massive storm brewing in the atmosphere!");
    snprintf(planet->scenario[1], 100, "Notable alien flora discovered!");
    snprintf(planet->scenario[2], 100, "Strange lights observed at night.");
    snprintf(planet->scenario[3], 100, "Dangerous creatures spotted on the surface.");
    snprintf(planet->scenario[4], 100, "Ancient ruins found under the sands.");
}

void travel_to_planet(const Planet *planet) {
    printf("Traveling to %s...\n", planet->name);
    sleep(2); // Simulate travel time
    printf("Successfully arrived at %s, which is %d light years away!\n", planet->name, planet->distance);
}

void explore_planet(const Planet *planet) {
    // Randomly select a scenario to explore
    int scenario_index = rand() % MAX_SCENARIOS;
    printf("Exploring %s...\n", planet->name);
    sleep(1);
    printf("Encountered scenario: %s\n", planet->scenario[scenario_index]);

    if (planet->danger_level > 3) {
        printf("Warning! The danger level is high at this planet! Proceed with caution!\n");
    } else {
        printf("This planet seems relatively safe for exploration!\n");
    }

    if (planet->resources > 0) {
        printf("Gathering resources... You collected %d units of resources!\n", planet->resources);
    } else {
        printf("Unfortunately, there are no resources left to collect on this planet.\n");
    }
}

int main() {
    srand(time(0)); // Seed the random number generator

    Planet planets[MAX_PLANETS];
    initialize_planet(&planets[0], "Zorath", 10, 8, 2);
    initialize_planet(&planets[1], "Galactica", 15, 5, 4);
    initialize_planet(&planets[2], "Froxis", 7, 10, 1);
    initialize_planet(&planets[3], "Nebulon", 20, 0, 5);
    initialize_planet(&planets[4], "Elysium", 12, 7, 3);

    printf("Welcome to the Cosmic Explorer!\n");
    printf("Prepare for an adventure through the cosmos!\n");
    printf("Let's discover some thrilling new planets!\n\n");

    for (int i = 0; i < MAX_PLANETS; i++) {
        travel_to_planet(&planets[i]);
        explore_planet(&planets[i]);
        printf("\n");
    }

    printf("Adventure completed! Thank you for exploring the cosmos with us!\n");

    return 0;
}