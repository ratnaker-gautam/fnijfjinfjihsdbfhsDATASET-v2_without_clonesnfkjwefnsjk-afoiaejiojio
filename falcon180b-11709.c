//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_TRIALS 1000
#define NUM_ALIENS 10
#define ALIEN_INVASION_PROBABILITY 0.5
#define ALIEN_INVASION_THRESHOLD 5

int main() {
    int i, j, num_invasions = 0;
    double probability_sum = 0.0;
    char choice;

    // Seed the random number generator
    srand(time(NULL));

    // Run the simulation
    for (i = 0; i < NUM_TRIALS; i++) {
        // Reset the probability sum for each trial
        probability_sum = 0.0;

        // Roll the dice for each alien
        for (j = 0; j < NUM_ALIENS; j++) {
            if (rand() % 2 == 1) {
                // Alien invades
                probability_sum += 1.0;
                num_invasions++;
            }
        }

        // Check if the invasion probability threshold has been reached
        if (probability_sum >= ALIEN_INVASION_THRESHOLD) {
            printf("Alien invasion detected in trial %d.\n", i + 1);
        }
    }

    // Print the results
    printf("Number of alien invasions: %d\n", num_invasions);
    printf("Total trials: %d\n", NUM_TRIALS);
    printf("Invasion probability threshold: %.2f\n", ALIEN_INVASION_THRESHOLD);
    printf("Alien invasion probability: %.2f%%\n", (double)num_invasions / NUM_TRIALS * 100.0);

    // Ask the user if they want to run the simulation again
    printf("Do you want to run the simulation again? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        main();
    } else {
        return 0;
    }
}