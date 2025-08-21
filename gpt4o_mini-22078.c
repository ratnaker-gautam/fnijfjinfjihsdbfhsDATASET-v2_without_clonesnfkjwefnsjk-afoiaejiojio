//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SAMPLES 10000 // Number of simulations for probability calculation

// Function to generate a random alien invasion occurrence
int simulate_invasion() {
    // Random chance of alien invasion
    // Let's assume a 1 in 100 chance for each simulation
    if (rand() % 100 < 1) {
        return 1; // Invasion occurred
    }
    return 0; // No invasion
}

// Function to calculate the probability based on simulations
double calculate_probability(int num_samples) {
    int invasions = 0;

    for (int i = 0; i < num_samples; i++) {
        invasions += simulate_invasion();
    }

    return (double) invasions / num_samples * 100; // Return percentage
}

// Function to provide recommendations based on the probability
void invasion_risk_assessment(double probability) {
    if (probability > 5.0) {
        printf("Warning: High probability of alien invasion! (%.2f%%)\n", probability);
        printf("Recommendations:\n");
        printf("- Fortify your shelters.\n");
        printf("- Stock up on food and supplies.\n");
        printf("- Keep communication devices ready.\n");
    } else if (probability > 1.0) {
        printf("Caution: Moderate probability of alien invasion! (%.2f%%)\n", probability);
        printf("Recommendations:\n");
        printf("- Stay aware of news updates.\n");
        printf("- Consider having an emergency kit ready.\n");
    } else {
        printf("Low probability of alien invasion. (%.2f%%)\n", probability);
        printf("Recommendations:\n");
        printf("- Enjoy your day! Nothing to worry about.\n");
    }
}

// Function to display the simulation results
void display_simulation_results(double probability) {
    printf("\n--- Alien Invasion Probability Calculator ---\n");
    printf("Total Simulations: %d\n", NUM_SAMPLES);
    printf("Invasion Probability: %.2f%%\n", probability);
    invasion_risk_assessment(probability);
}

int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("Gathering data...\n");

    // Calculate the probability of alien invasion
    double invasion_probability = calculate_probability(NUM_SAMPLES);

    // Display the results
    display_simulation_results(invasion_probability);

    return 0;
}