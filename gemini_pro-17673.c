//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: retro
// Greetings, Earthlings! Prepare for the impending Alien Invasion Probability Calculator!

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Define the probability ranges for each invasion event
#define PROB_UFO_SIGHTING     0.1
#define PROB_ALIEN_ABDUCTION   0.05
#define PROB_COMPLETE_INVASION 0.01

// Declare the functions
void calculateProbability(double probability);
void printOutcome(int outcome);

// Main function - where the extraterrestrial adventure begins!
int main(void) {
    // Initialize the random number generator - let fate take its course...
    srand(time(NULL));

    // Display the ominous message - prepare for the unknown!
    printf("\n\n<< Alien Invasion Probability Calculator >>\n\n");

    // Calculate and display the probability of each event - suspense intensifies!
    calculateProbability(PROB_UFO_SIGHTING);
    calculateProbability(PROB_ALIEN_ABDUCTION);
    calculateProbability(PROB_COMPLETE_INVASION);

    // Determine the outcome - will Earth become a cosmic colony?
    int outcome = rand() % 3;
    printOutcome(outcome);

    // Farewell, Earthlings! May your planet remain free from extraterrestrial domination.
    printf("\n\n<< End of Transmission >>\n\n");
    return 0;
}

// Calculate the probability of an invasion event - the suspense builds!
void calculateProbability(double probability) {
    double random = (double) rand() / (double) RAND_MAX;
    printf("Probability of event: %f%%\n", probability * 100);
    if (random < probability) {
        printf("** Brace yourselves, the event is imminent! **\n\n");
    } else {
        printf("** Phew! Crisis averted for now... **\n\n");
    }
}

// Print the outcome of the invasion - Earth's fate revealed!
void printOutcome(int outcome) {
    switch (outcome) {
        case 0:
            printf("\n\n** Earth remains safe from alien invasion! **\n");
            printf("Congratulations, you've dodged the cosmic bullet this time.\n\n");
            break;
        case 1:
            printf("\n\n** UFOs descend upon Earth! **\n");
            printf("Prepare for close encounters of the third kind.\n\n");
            break;
        case 2:
            printf("\n\n** Aliens abduct unsuspecting Earthlings! **\n");
            printf("The truth is out there, and it's coming for you.\n\n");
            break;
        default:
            printf("\n\n** Error: Invasion outcome unknown! **\n");
            printf("Prepare for the worst and hope for the best.\n\n");
    }
}