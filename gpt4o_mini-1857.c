//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Constants for the simulation
#define MAX_TIME 1000 // Maximum time in days for the simulation
#define INITIAL_POPULATION 1000 // Initial population for the model
#define ALIEN_ARRIVAL_RATE 0.05 // Rate at which aliens arrive each day
#define HUMAN_TRANSMISSION_RATE 0.02 // Rate of alien influence on humans
#define HUMAN_DEATH_RATE 0.01 // Rate at which humans can perish

// Structure to hold population data
typedef struct {
    int humanPopulation;
    int alienInvaders;
    int days;
    double alienProbability;
} PopulationData;

// Function to simulate alien invasion
void simulateInvasion(PopulationData *data) {
    for (data->days = 0; data->days < MAX_TIME; data->days++) {
        // Check for alien arrival
        double alienChance = (double)rand() / RAND_MAX;
        if (alienChance < ALIEN_ARRIVAL_RATE) {
            data->alienInvaders++;
        }

        // Calculate effects on humans
        for (int i = 0; i < data->humanPopulation; i++) {
            double influenceChance = (double)rand() / RAND_MAX;
            if (influenceChance < HUMAN_TRANSMISSION_RATE) {
                data->humanPopulation--;
            }
        }

        // Process human death due to invasion
        for (int i = 0; i < data->humanPopulation; i++) {
            double deathChance = (double)rand() / RAND_MAX;
            if (deathChance < HUMAN_DEATH_RATE) {
                data->humanPopulation--;
            }
        }

        // Calculate the probability of invasion based on current alien population
        data->alienProbability = (double)data->alienInvaders / INITIAL_POPULATION;
        printf("Day %3d: Humans = %4d, Aliens = %4d, Invasion Probability = %.2f%%\n",
                data->days, data->humanPopulation, data->alienInvaders,
                data->alienProbability * 100);
        
        // Exit if the human population is zero
        if (data->humanPopulation <= 0) {
            printf("All humans have perished! Aliens have invaded successfully by day %d.\n", data->days);
            break;
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize population data
    PopulationData data;
    data.humanPopulation = INITIAL_POPULATION;
    data.alienInvaders = 0;
    data.days = 0;
    data.alienProbability = 0.0;

    // Start the simulation
    printf("Starting Alien Invasion Simulation...\n");
    printf("Initial Human Population: %d\n", INITIAL_POPULATION);
    printf("Alien Arrival Rate: %.2f\n", ALIEN_ARRIVAL_RATE);
    printf("Human Transmission Rate: %.2f\n", HUMAN_TRANSMISSION_RATE);
    printf("Human Death Rate: %.2f\n\n", HUMAN_DEATH_RATE);
    
    simulateInvasion(&data);

    // Final report
    if (data.humanPopulation > 0) {
        printf("Survivors! Humans remain at %d after %d days\n", data.humanPopulation, data.days);
    } else {
        printf("Total Aliens Invaded: %d\n", data.alienInvaders);
    }

    return 0;
}