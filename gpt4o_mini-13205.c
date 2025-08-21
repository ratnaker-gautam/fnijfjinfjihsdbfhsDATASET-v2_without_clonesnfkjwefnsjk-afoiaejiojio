//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
double calculateAlienInvasionProbability(int numberOfPlanets, double baseProbability);
void displayResults(int numberOfPlanets, double invasionProbability);
void runSimulation(int iterations);
void generateRandomPlanets(int *planets, int count);
double getUserInput();

// Constants for the simulation
#define MAX_PLANETS 100
#define BASE_PROBABILITY 0.02

int main() {
    srand(time(0)); // Seed random number generator
    int numberOfPlanets;
    double invasionProbability;

    printf("*********************************\n");
    printf("* Alien Invasion Probability App *\n");
    printf("*********************************\n");

    // Get user input
    numberOfPlanets = getUserInput();

    // Calculate invasion probability based on user input
    invasionProbability = calculateAlienInvasionProbability(numberOfPlanets, BASE_PROBABILITY);

    // Display results
    displayResults(numberOfPlanets, invasionProbability);

    // Run a simulation to visualize invasion probabilities
    int iterations;
    printf("Enter the number of iterations for the invasion simulation (e.g., 1000): ");
    scanf("%d", &iterations);
    runSimulation(iterations);

    printf("Thank you for using the Alien Invasion Probability App!\n");
    return 0;
}

// Function to calculate invasion probability
double calculateAlienInvasionProbability(int numberOfPlanets, double baseProbability) {
    double totalProbability = 1.0 - pow((1 - baseProbability), numberOfPlanets);
    return totalProbability * 100; // Convert to percentage
}

// Function to display results
void displayResults(int numberOfPlanets, double invasionProbability) {
    printf("\nFor %d planets:\n", numberOfPlanets);
    printf("The probability of an alien invasion is: %.2f%%\n", invasionProbability);
}

// Function to run the simulation
void runSimulation(int iterations) {
    int invasionCount = 0;
    int planets[MAX_PLANETS];

    for (int i = 0; i < iterations; i++) {
        generateRandomPlanets(planets, MAX_PLANETS);
        double invasionProbability = calculateAlienInvasionProbability(planets[rand() % MAX_PLANETS], BASE_PROBABILITY);
        if (invasionProbability > 0.0) {
            invasionCount++;
        }
    }

    printf("After running %d simulations, invasions occurred %d times.\n", iterations, invasionCount);
}

// Function to generate random number of planets
void generateRandomPlanets(int *planets, int count) {
    for (int i = 0; i < count; i++) {
        planets[i] = rand() % 10 + 1; // Generate between 1 and 10 planets
    }
}

// Function to get user input safely
double getUserInput() {
    double input;
    while (1) {
        printf("Enter the number of planets (max %d): ", MAX_PLANETS);
        scanf("%lf", &input);
        if (input > 0 && input <= MAX_PLANETS) {
            return input;
        } else {
            printf("Invalid number. Please enter a number between 1 and %d.\n", MAX_PLANETS);
        }
    }
}