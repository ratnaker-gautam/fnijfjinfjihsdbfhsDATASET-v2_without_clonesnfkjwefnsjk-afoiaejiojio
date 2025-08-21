//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate exponential probability
double calculate_exponential_probability(int sightings, int unexplained, int advancements) {
    // Basic calculation based on sightings, unexplained phenomena and advancements
    double baseProbability = (double)sightings / (unexplained + 1); // Adding 1 to avoid division by zero
    double enhancementFactor = pow(1.05, advancements); // Each advancement increases probability
    return baseProbability * enhancementFactor;
}

// Function to simulate user input and output
void user_interaction() {
    int sightings, unexplained, advancements;
    char choice;

    while (1) {
        printf("Welcome to the Alien Invasion Probability Calculator!\n");
        printf("Enter the number of alien sightings: ");
        scanf("%d", &sightings);

        printf("Enter the number of unexplained phenomena: ");
        scanf("%d", &unexplained);

        printf("Enter the number of recent technological advancements: ");
        scanf("%d", &advancements);

        // Calculate the probability of alien invasion
        double probability = calculate_exponential_probability(sightings, unexplained, advancements);
        printf("The calculated probability of an alien invasion is: %.2f\n", probability);

        // Determine invasion likelihood
        if (probability > 1.0) {
            printf("Warning: The probability exceeds 100%%! Prepare for an invasion!\n");
        } else if (probability > 0.5) {
            printf("Caution: There is a considerable chance of an invasion.\n");
        } else {
            printf("Low probability: No imminent invasion detected. Relax.\n");
        }

        // Ask the user if they want to continue
        printf("Do you want to calculate another probability? (Y/N): ");
        scanf(" %c", &choice);

        // Convert choice to uppercase for consistency
        choice = toupper(choice);
        if (choice != 'Y') {
            break; // Exit loop if user does not choose to continue
        }
    }
    printf("Thank you for using the Alien Invasion Probability Calculator. Stay safe!\n");
}

int main() {
    user_interaction();
    return 0;
}