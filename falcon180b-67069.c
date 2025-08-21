//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: intelligent
// Alien Invasion Probability Calculator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define variables
int num_planets;
int num_inhabited_planets;
int num_inhabited_planets_destroyed;
int num_inhabited_planets_survived;
int num_simulations;
double probability;

// Function prototypes
void run_simulation(void);
void display_results(void);

// Main function
int main() {
    srand(time(NULL)); // Seed random number generator with current time
    num_simulations = 100000; // Number of simulations to run
    num_planets = 0;
    num_inhabited_planets = 0;
    num_inhabited_planets_destroyed = 0;
    num_inhabited_planets_survived = 0;
    
    for (int i = 0; i < num_simulations; i++) {
        run_simulation();
    }
    
    probability = (double)num_inhabited_planets_destroyed / num_inhabited_planets;
    display_results();
    
    return 0;
}

// Run a single simulation
void run_simulation() {
    num_planets++;
    
    int is_inhabited = rand() % 2; // Randomly determine if planet is inhabited (1) or not (0)
    
    if (is_inhabited == 1) {
        num_inhabited_planets++;
        
        int is_destroyed = rand() % 2; // Randomly determine if inhabited planet is destroyed (1) or not (0)
        
        if (is_destroyed == 1) {
            num_inhabited_planets_destroyed++;
        } else {
            num_inhabited_planets_survived++;
        }
    }
}

// Display results of simulations
void display_results() {
    printf("Total number of planets: %d\n", num_planets);
    printf("Number of inhabited planets: %d\n", num_inhabited_planets);
    printf("Number of inhabited planets destroyed: %d\n", num_inhabited_planets_destroyed);
    printf("Number of inhabited planets survived: %d\n", num_inhabited_planets_survived);
    printf("Probability of alien invasion: %.2f%%\n", probability * 100);
}