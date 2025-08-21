//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_POPULATION 1000000
#define INITIAL_WEAPON_STOCK 100
#define MAX_CHANCE 100

// Structure to hold the state of the world
typedef struct {
    int humanPopulation;
    int weaponStock;
    int alienInvasionProbability;
} WorldState;

// Function to calculate alien invasion probability based on world parameters
int calculateProbability(WorldState *state) {
    int baseProbability = 50; // Base probability
    int populationFactor = (state->humanPopulation < MAX_POPULATION) ? 
                            (MAX_POPULATION - state->humanPopulation) / (double)MAX_POPULATION * 50 : 0;
    int weaponFactor = (state->weaponStock < INITIAL_WEAPON_STOCK) ?
                       (INITIAL_WEAPON_STOCK - state->weaponStock) / (double)INITIAL_WEAPON_STOCK * 30 : 0;

    int totalProbability = baseProbability + populationFactor - weaponFactor;
    return totalProbability > MAX_CHANCE ? MAX_CHANCE : totalProbability < 0 ? 0 : totalProbability;
}

// Function to simulate a day in the post-apocalyptic world
void simulateDay(WorldState *state) {
    int randomEvent = rand() % 10; // Random event to affect world state

    // Simulate a random event like alien scouting or weapon stock depletion
    if(randomEvent < 3) {
        printf("An alien scout was sighted nearby! Increase in invasion probability.\n");
        state->alienInvasionProbability += 10;
    } else if(randomEvent < 6) {
        printf("Scavengers have found extra weapons!\n");
        if (state->weaponStock < INITIAL_WEAPON_STOCK) {
            state->weaponStock++;
            printf("Weapon stock increased to %d.\n", state->weaponStock);
        }
    } else {
        printf("The day passed without any significant events.\n");
    }

    // Calculate the new invasion probability
    state->alienInvasionProbability = calculateProbability(state);
    printf("Current alien invasion probability: %d%%\n", state->alienInvasionProbability);
}

// Main program
int main() {
    srand(time(NULL)); // Seed for random number generator

    WorldState currentWorld;
    currentWorld.humanPopulation = MAX_POPULATION;
    currentWorld.weaponStock = INITIAL_WEAPON_STOCK;
    currentWorld.alienInvasionProbability = 0;

    printf("=== Post-Apocalyptic Alien Invasion Probability Calculator ===\n");
    printf("Initial World State:\n");
    printf("Human Population: %d\n", currentWorld.humanPopulation);
    printf("Weapon Stock: %d\n", currentWorld.weaponStock);
    printf("Initial Alien Invasion Probability: %d%%\n", currentWorld.alienInvasionProbability);

    while(1) {
        char userInput;
        printf("Press 's' to simulate another day or 'q' to quit: ");
        userInput = getchar();
        while(getchar() != '\n'); // Clear input buffer

        if (userInput == 's') {
            simulateDay(&currentWorld);

            if (currentWorld.alienInvasionProbability >= MAX_CHANCE) {
                printf("ALERT: The alien invasion is imminent! Prepare for battle!\n");
                break;
            }
        } else if (userInput == 'q') {
            printf("Quitting the simulation... Good luck surviving!\n");
            break;
        } else {
            printf("Invalid input. Please try again.\n");
        }
    }

    return 0;
}