//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SAMPLES 100000
#define TARGET_EVENT_CHANCE 0.00001 // Chance for aliens to invade per sample

// Function prototypes
double calculate_invasion_probability(int num_samples);
void simulate_invasion(int samples, int* invasion_count);
void display_results(double probability, int invasion_count, int samples);

int main() {
    int invasion_count = 0;
    double probability;

    // Seed for random number generation
    srand(time(NULL));
    
    // Calculate the invasion probability
    probability = calculate_invasion_probability(NUM_SAMPLES);
    
    // Simulate the invasion with the number of samples
    simulate_invasion(NUM_SAMPLES, &invasion_count);

    // Display the results
    display_results(probability, invasion_count, NUM_SAMPLES);

    return 0;
}

// Function to calculate invasion probability
double calculate_invasion_probability(int num_samples) {
    return TARGET_EVENT_CHANCE * num_samples;
}

// Function to simulate alien invasion
void simulate_invasion(int samples, int* invasion_count) {
    for (int i = 0; i < samples; i++) {
        // Randomly determine if an alien invasion occurs based on the defined chance
        if ((double)rand() / RAND_MAX < TARGET_EVENT_CHANCE) {
            (*invasion_count)++;
        }
    }
}

// Function to display results
void display_results(double probability, int invasion_count, int samples) {
    printf("Invasion Probability Calculation:\n");
    printf("----------------------------------\n");
    printf("Using %d samples, we predicted an average of %.5f invasions.\n", samples, probability);
    printf("Actual number of invasions observed in simulation: %d\n", invasion_count);
    
    if (invasion_count > 0) {
        printf("Invasion occurred! Probability was confirmed.\n");
    } else {
        printf("No invasion occurred. Probability was not confirmed.\n");
    }
    
    printf("\nThank you for using the Alien Invasion Probability Calculator!\n");
}

// Function to gather user input for custom parameters
void gather_user_input() {
    int samples;
    
    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("Please enter the number of samples to simulate (greater than zero): ");
    
    while (1) {
        scanf("%d", &samples);
        if (samples > 0) {
            break;
        } else {
            printf("Invalid input. Please enter a number greater than zero: ");
        }
    }
    
    int invasion_count = 0;
    double probability = calculate_invasion_probability(samples);
    simulate_invasion(samples, &invasion_count);
    
    display_results(probability, invasion_count, samples);
}

// Function to start the program with user-defined samples
void start_with_user_defined_samples() {
    gather_user_input();
}