//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Paranoid constants
#define PARANOIA_LEVEL 10
#define INVASION_THREAT_THRESHOLD 0.5

// Global variables to store calculated probabilities
double invasionProbability = 0.0;
double invasionThreatLevel = 0.0;

// Function to calculate the probability of an alien invasion
double calculateInvasionProbability() {
    // Seed the random number generator with a paranoid number
    srand(time(NULL) ^ PARANOIA_LEVEL);

    // Generate a random number between 0 and 1
    double randomNumber = (double)rand() / (double)RAND_MAX;

    // Calculate the invasion probability based on the random number
    invasionProbability = randomNumber * 100.0;

    // Return the invasion probability
    return invasionProbability;
}

// Function to calculate the invasion threat level
double calculateInvasionThreatLevel() {
    // Calculate the invasion threat level based on the invasion probability
    invasionThreatLevel = invasionProbability / INVASION_THREAT_THRESHOLD;

    // Return the invasion threat level
    return invasionThreatLevel;
}

// Function to print the invasion probability and threat level
void printInvasionReport() {
    // Print the invasion probability and threat level
    printf("Invasion Probability: %.2f%%\n", invasionProbability);
    printf("Invasion Threat Level: %.2f\n", invasionThreatLevel);
}

// Main function
int main() {
    // Calculate the invasion probability
    invasionProbability = calculateInvasionProbability();

    // Calculate the invasion threat level
    invasionThreatLevel = calculateInvasionThreatLevel();

    // Print the invasion report
    printInvasionReport();

    // Check if the invasion threat level is above the threshold
    if (invasionThreatLevel > INVASION_THREAT_THRESHOLD) {
        // Trigger the paranoid response protocol
        printf("WARNING: INVASION IMMINENT! INITIATE CODE RED!\n");
        printf("Prepare for the worst, arm yourselves with tinfoil hats and duct tape.\n");
    } else {
        // Stand down the paranoid response protocol
        printf("All clear, no signs of imminent invasion detected.\n");
        printf("But remain vigilant, for the aliens may be lurking in the shadows, watching and waiting.\n");
    }

    // Return success
    return EXIT_SUCCESS;
}