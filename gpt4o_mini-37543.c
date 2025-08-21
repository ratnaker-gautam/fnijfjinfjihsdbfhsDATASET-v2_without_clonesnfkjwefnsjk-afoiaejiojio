//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SAMPLES 10000

// Function to calculate the probability of alien invasion based on given parameters
double calculate_invasion_probability(double population_density, double technological_level, int sightings, int historical_events) {
    double base_probability = 0.01; // Base probability of invasion
    double density_factor = population_density / 1000.0; // Normalize population density
    double tech_factor = pow(technological_level / 10.0, 2); // Square technological level for impact
    double sight_factor = log(sightings + 1); // Logarithmic impact of sightings
    double historical_factor = 1.0 + (historical_events * 0.05); // Adjust for historical events

    // Calculate combined probability
    double invasion_probability = base_probability * density_factor * tech_factor * sight_factor * historical_factor;

    // Ensure probability does not exceed 1.0
    if (invasion_probability > 1.0) {
        invasion_probability = 1.0;
    }

    return invasion_probability;
}

// Function to gather user input and validate it
void gather_user_input(double *population_density, double *technological_level, int *sightings, int *historical_events) {
    printf("Enter the population density (people per square km): ");
    scanf("%lf", population_density);
    while (*population_density < 0) {
        printf("Population density cannot be negative. Please enter a valid value: ");
        scanf("%lf", population_density);
    }

    printf("Enter the technological level (1 to 10, with 10 being the most advanced): ");
    scanf("%lf", technological_level);
    while (*technological_level < 1 || *technological_level > 10) {
        printf("Please enter a technological level between 1 and 10: ");
        scanf("%lf", technological_level);
    }

    printf("Enter the number of alien sightings recorded: ");
    scanf("%d", sightings);
    while (*sightings < 0) {
        printf("Number of sightings cannot be negative. Please enter a valid value: ");
        scanf("%d", sightings);
    }

    printf("Enter the number of historical alien invasion events: ");
    scanf("%d", historical_events);
    while (*historical_events < 0) {
        printf("Number of historical events cannot be negative. Please enter a valid value: ");
        scanf("%d", historical_events);
    }
}

// Function to simulate multiple probability calculations
void simulate_probability(int samples, double population_density, double technological_level, int sightings, int historical_events) {
    double probabilities[MAX_SAMPLES];
    double avg_probability = 0.0;
    
    // Running the simulation
    for (int i = 0; i < samples; i++) {
        probabilities[i] = calculate_invasion_probability(population_density, technological_level, sightings, historical_events);
        avg_probability += probabilities[i];
    }
    
    avg_probability /= samples;
    
    printf("Average probability of alien invasion over %d samples: %.4f\n", samples, avg_probability);
}

// Main function
int main() {
    double population_density;
    double technological_level;
    int sightings;
    int historical_events;

    // Gather user input
    gather_user_input(&population_density, &technological_level, &sightings, &historical_events);

    printf("Calculating alien invasion probability...\n");
    
    // Calculate the probability once
    double invasion_probability = calculate_invasion_probability(population_density, technological_level, sightings, historical_events);
    printf("Single probability of alien invasion: %.4f\n", invasion_probability);

    // Simulate multiple samples for averaging
    int samples = 1000; // Modify this for a larger or smaller sample size
    simulate_probability(samples, population_density, technological_level, sightings, historical_events);
    
    return 0;
}