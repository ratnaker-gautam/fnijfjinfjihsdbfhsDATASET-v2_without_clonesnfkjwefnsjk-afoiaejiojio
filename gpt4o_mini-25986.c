//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIGHTINGS 100

// Function to validate input as a positive integer
int validate_input(const char *input) {
    char *endptr;
    long val = strtol(input, &endptr, 10);
    
    // Check for invalid input and overflow
    if (*endptr != '\0' || endptr == input || val < 0 || val > MAX_SIGHTINGS) {
        return -1;
    }
    return (int)val;
}

// Function to calculate probability of invasion
double calculate_probability(int sightings, double reliability) {
    if (sightings < 1 || reliability < 0 || reliability > 100) {
        return -1; // Invalid inputs
    }

    // Basic formula: probability = (sightings * reliability) / 100
    double probability = (double)(sightings * reliability) / 100;
    return probability > 1.0 ? 1.0 : probability; // Cap at 1.0
}

int main() {
    char input_sightings[10];
    char input_reliability[10];
    int sightings;
    double reliability;

    printf("Welcome to the Alien Invasion Probability Calculator\n");
    
    // Get number of sightings from user
    printf("Enter the number of alien sightings (1 to %d): ", MAX_SIGHTINGS);
    fgets(input_sightings, sizeof(input_sightings), stdin);
    if ((sightings = validate_input(input_sightings)) == -1) {
        fprintf(stderr, "Invalid number of sightings. Please enter a positive integer.\n");
        return EXIT_FAILURE;
    }

    // Get reliability percentage from user
    printf("Enter the reliability of sightings (0 to 100): ");
    fgets(input_reliability, sizeof(input_reliability), stdin);
    reliability = strtod(input_reliability, NULL);
    
    if (reliability < 0 || reliability > 100) {
        fprintf(stderr, "Invalid reliability value. Please enter a number between 0 and 100.\n");
        return EXIT_FAILURE;
    }

    // Calculate the invasion probability
    double probability = calculate_probability(sightings, reliability);
    if (probability == -1) {
        fprintf(stderr, "Error in calculating probability. Please check inputs.\n");
        return EXIT_FAILURE;
    }

    // Print the probability of invasion
    printf("The probability of an alien invasion is: %.2f%%\n", probability * 100);
    return EXIT_SUCCESS;
}