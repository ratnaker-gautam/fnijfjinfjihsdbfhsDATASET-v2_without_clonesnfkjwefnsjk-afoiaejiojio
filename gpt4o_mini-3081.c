//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants representing the average number of UFO sightings and extraterrestrial encounters
#define AVERAGE_UFO_SIGHTINGS 10.0
#define AVERAGE_ENCOUNTERS 2.0

// Function to calculate the probability of an alien invasion based on Poisson distribution
double calculatePoissonProbability(double lambda, int k) {
    double result = (pow(lambda, k) * exp(-lambda)) / factorial(k);
    return result;
}

// Function to calculate factorial
int factorial(int n) {
    if (n <= 1) 
        return 1;
    else 
        return n * factorial(n - 1);
}

// Function to calculate the overall probability of an alien invasion
double computeInvasionProbability(int totalSightings) {
    double ufo_probability = calculatePoissonProbability(AVERAGE_UFO_SIGHTINGS, totalSightings);
    double encounter_probability = calculatePoissonProbability(AVERAGE_ENCOUNTERS, totalSightings);

    // Assuming independence, we multiply the probabilities for invasion
    double invasion_probability = ufo_probability * encounter_probability;
    return invasion_probability;
}

// Function to display the result
void displayProbability(int totalSightings, double probability) {
    printf("Total UFO Sightings: %d\n", totalSightings);
    printf("Calculated Probability of Alien Invasion: %.6f\n", probability);
    if(probability > 0.5) {
        printf("Warning: High probability of an alien invasion!\n");
    } else {
        printf("Low probability of an alien invasion. Stay calm!\n");
    }
}

int main() {
    int totalSightings;
    
    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("Please enter the total number of UFO sightings you have reported (0-100): ");
    scanf("%d", &totalSightings);
    
    // Validate the input
    while(totalSightings < 0 || totalSightings > 100) {
        printf("Invalid input. Please enter a number between 0 and 100: ");
        scanf("%d", &totalSightings);
    }

    // Calculate the invasion probability
    double invasionProb = computeInvasionProbability(totalSightings);
    
    // Display the result
    displayProbability(totalSightings, invasionProb);

    return 0;
}