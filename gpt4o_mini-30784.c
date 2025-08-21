//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
float calculateProbability(int, int, int);
void displayResults(float, int, int);
void welcomeMessage();

int main() {
    int population, encounters, technology;
    welcomeMessage();

    printf("Enter the current population of Earth (in billions): ");
    scanf("%d", &population);
    printf("Enter the number of reported alien encounters: ");
    scanf("%d", &encounters);
    printf("Enter Earth's technology level (1-10): ");
    scanf("%d", &technology);

    // Calculate probability of an alien invasion
    float invasionProbability = calculateProbability(population, encounters, technology);
    
    // Display the results
    displayResults(invasionProbability, encounters, technology);
    
    return 0;
}

// Function to display a welcoming message
void welcomeMessage() {
    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("This program will estimate the probability of an alien invasion\n");
    printf("based on Earth's population, alien encounters, and technology level.\n");
    printf("Let us embark on this mathematical adventure together!\n\n");
}

// Function to calculate the probability of an alien invasion
float calculateProbability(int population, int encounters, int technology) {
    // Forces of nature and alien encounters combined,
    // A formula emerges, perfectly aligned.
    float baseProbability = (float)encounters / (population + 1);  // +1 to avoid division by zero
    float techFactor = pow(technology / 10.0, 2); // Technology matters!

    // The final invasion probability we seek,
    // Derived from equations in mystique.
    float invasionProbability = baseProbability * techFactor * 100; // Percentage
    return invasionProbability;
}

// Function to display the results of the invasion probability
void displayResults(float invasionProbability, int encounters, int technology) {
    printf("\n--- Invasion Probability Analysis ---\n");
    printf("Based on %d reported alien encounters and technology level of %d:\n", encounters, technology);
    printf("The probability of an alien invasion is approximately: %.2f%%\n", invasionProbability);

    // Interpret the probability
    if (invasionProbability < 5.0) {
        printf("The skies are clear, fear not, dear friend!\n");
    } else if (invasionProbability < 20.0) {
        printf("The signs are troubling, vigilance is wise.\n");
    } else {
        printf("Beware, for the alien shadows rise!\n");
    }
    printf("-------------------------------------\n");
}