//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ALIEN_TYPES 5
#define LOCATION_COUNT 3
#define TIME_PERIODS 10
#define SIMULATIONS 10000

const char *alien_types[ALIEN_TYPES] = {
    "Zorgons", 
    "Glimmer Beasts", 
    "Flibbertygibbets", 
    "Invisibronoids", 
    "Tentacularis"
};

const char *locations[LOCATION_COUNT] = {
    "Earth's Surface", 
    "Space Station Alpha", 
    "Mars Colony"
};

struct AlienInvasion {
    char *type;
    char *location;
    int time_period;
};

// Function to generate random invasions
struct AlienInvasion generate_invasion() {
    struct AlienInvasion invasion;
    invasion.type = (char *)alien_types[rand() % ALIEN_TYPES];
    invasion.location = (char *)locations[rand() % LOCATION_COUNT];
    invasion.time_period = rand() % TIME_PERIODS + 1;
    return invasion;
}

// Function to simulate invasions
void simulate_invasions() {
    struct AlienInvasion invasions[SIMULATIONS];
    int i, invasion_count[ALIEN_TYPES][LOCATION_COUNT][TIME_PERIODS] = {{{0}}};

    // Generate a number of random invasions
    for (i = 0; i < SIMULATIONS; i++) {
        invasions[i] = generate_invasion();
        invasion_count[invasions[i].type - alien_types[0]][invasions[i].location - locations[0]][invasions[i].time_period - 1]++;
    }

    // Display invasion probabilities
    printf("Alien Invasion Probability Report:\n");
    printf("------------------------------------\n");
    
    for (int t = 0; t < TIME_PERIODS; t++) {
        for (int l = 0; l < LOCATION_COUNT; l++) {
            for (int a = 0; a < ALIEN_TYPES; a++) {
                if (invasion_count[a][l][t]) {
                    double probability = (double)invasion_count[a][l][t] / (double)SIMULATIONS * 100;
                    printf("Probability of %s invading %s in time period %d: %.2f%%\n", 
                            alien_types[a], locations[l], t + 1, probability);
                }
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    
    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("Prepare for invasion simulations...\n");
    
    simulate_invasions();
    
    printf("Simulation complete! May the odds be ever in your favor.\n");

    return 0;
}