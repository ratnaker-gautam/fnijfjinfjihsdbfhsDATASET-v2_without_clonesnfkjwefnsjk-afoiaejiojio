//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to calculate the probability of alien invasion
double calculateAlienInvasionProbability(int numReports, double encounterRate) {
    // Probability of having an encounter
    return 1 - pow((1 - encounterRate), numReports);
}

// Function to simulate reports from random locations
void simulateAlienReports(int totalLocations, double encounterRate, int *reportCount) {
    // Seed for random number generator
    srand(time(NULL));

    for (int i = 0; i < totalLocations; i++) {
        // Simulate if an alien encounter occurs
        if ((double)rand() / RAND_MAX < encounterRate) {
            reportCount[i] = 1; // Encounter occurred
        } else {
            reportCount[i] = 0; // No encounter
        }
    }
}

// Function to count total reports of alien encounters
int countTotalReports(int *reportCount, int size) {
    int totalReports = 0;
    for (int i = 0; i < size; i++) {
        totalReports += reportCount[i];
    }
    return totalReports;
}

int main() {
    const int TOTAL_LOCATIONS = 100; // Define total number of locations
    double encounterRate = 0.05; // 5% chance for an encounter
    int reportCount[TOTAL_LOCATIONS];

    // Simulate alien reports
    simulateAlienReports(TOTAL_LOCATIONS, encounterRate, reportCount);

    // Count total reports from simulations
    int totalReports = countTotalReports(reportCount, TOTAL_LOCATIONS);
    
    // Calculate invasion probability based on reports
    double invasionProbability = calculateAlienInvasionProbability(totalReports, encounterRate);

    // Display results
    printf("Total Locations surveyed: %d\n", TOTAL_LOCATIONS);
    printf("Encounter Rate: %.2f%%\n", encounterRate * 100);
    printf("Total Reports of Alien Encounters: %d\n", totalReports);
    printf("Estimated Probability of Alien Invasion: %.4f\n", invasionProbability);

    // Feedback regarding alien invasion probability
    if (invasionProbability > 0.5) {
        printf("Warning: High probability of an alien invasion!\n");
    } else {
        printf("Low probability of alien invasion, you can relax...\n");
    }

    // Additional simulation
    printf("\nLet’s run additional simulations:\n");
    for (int iteration = 0; iteration < 5; iteration++) {
        simulateAlienReports(TOTAL_LOCATIONS, encounterRate, reportCount);
        totalReports = countTotalReports(reportCount, TOTAL_LOCATIONS);
        invasionProbability = calculateAlienInvasionProbability(totalReports, encounterRate);
        
        printf("Simulation %d: Total Reports: %d, Invasion Probability: %.4f\n", iteration + 1, totalReports, invasionProbability);
    }

    return 0;
}