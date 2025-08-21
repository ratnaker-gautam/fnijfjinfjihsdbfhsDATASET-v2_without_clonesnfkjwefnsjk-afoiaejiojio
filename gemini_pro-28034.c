//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent an alien invasion scenario
typedef struct {
    double probability;  // Probability of the invasion occurring
    int num_aliens;      // Number of aliens involved in the invasion
    int num_casualties; // Number of casualties caused by the invasion
} alien_invasion_scenario;

// Function to calculate the probability of an alien invasion
double calculate_invasion_probability(double distance_to_earth, double alien_population) {
    // Calculate the probability of the invasion based on the distance to Earth and the alien population
    double probability = exp(-distance_to_earth / 10000) * (alien_population / 1000000000);

    // Return the calculated probability
    return probability;
}

// Function to simulate an alien invasion
alien_invasion_scenario simulate_invasion(double invasion_probability) {
    // Generate a random number to determine if the invasion occurs
    double random_number = (double)rand() / RAND_MAX;

    // If the random number is less than the invasion probability, the invasion occurs
    alien_invasion_scenario scenario;
    if (random_number < invasion_probability) {
        // Generate a random number to determine the number of aliens involved in the invasion
        scenario.num_aliens = rand() % 1000 + 1;

        // Generate a random number to determine the number of casualties caused by the invasion
        scenario.num_casualties = rand() % 100 + 1;
    } else {
        // If the invasion does not occur, set the number of aliens and casualties to 0
        scenario.num_aliens = 0;
        scenario.num_casualties = 0;
    }

    // Calculate the probability of the invasion occurring
    scenario.probability = invasion_probability;

    // Return the simulated scenario
    return scenario;
}

// Function to print the results of the alien invasion simulation
void print_invasion_results(alien_invasion_scenario scenario) {
    // Print the probability of the invasion occurring
    printf("Probability of invasion: %.2f%%\n", scenario.probability * 100);

    // Print the number of aliens involved in the invasion
    printf("Number of aliens: %d\n", scenario.num_aliens);

    // Print the number of casualties caused by the invasion
    printf("Number of casualties: %d\n", scenario.num_casualties);
}

int main() {
    // Set the distance to Earth (in light years)
    double distance_to_earth = 100;

    // Set the alien population (in billions)
    double alien_population = 100;

    // Calculate the probability of an alien invasion
    double invasion_probability = calculate_invasion_probability(distance_to_earth, alien_population);

    // Simulate an alien invasion
    alien_invasion_scenario scenario = simulate_invasion(invasion_probability);

    // Print the results of the alien invasion simulation
    print_invasion_results(scenario);

    return 0;
}