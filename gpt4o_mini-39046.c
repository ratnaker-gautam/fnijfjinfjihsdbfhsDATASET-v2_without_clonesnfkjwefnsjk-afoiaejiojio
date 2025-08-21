//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to calculate probability of alien invasion
double calculateProbability(int reports, int totalEvents) {
    if (totalEvents == 0) return 0.0; // Prevent division by zero
    return (double)reports / totalEvents * 100.0; // Return probability as a percentage
}

// Function to simulate gathering reports of alien sightings
void gatherReports(int *reports, int *totalEvents) {
    srand(time(NULL)); // Seed random number generator
    *totalEvents = rand() % 100 + 1; // Simulate total events between 1 and 100
    *reports = rand() % (*totalEvents + 1); // Simulate reports between 0 and total events
}

void displayProbability(double probability) {
    printf("🚀 Exciting News! The probability of alien invasion is: %.2f%%!\n", probability);
    if (probability > 50.0) {
        printf("⚠️ Warning! It's likely that aliens are on their way! Prepare to defend Earth!\n");
    } else {
        printf("😊 Relax! The skies are clear for now. Enjoy your day!\n");
    }
}

int main() {
    int reports = 0, totalEvents = 0;
    double probability = 0.0;

    printf("🌌 Welcome to the Alien Invasion Probability Calculator! 🌌\n");
    printf("Get ready to find out if we are alone in the universe!\n");

    // Simulate gathering reports from sighting events
    gatherReports(&reports, &totalEvents);
    
    // Calculate invasion probability based on the gathered reports
    probability = calculateProbability(reports, totalEvents);

    // Display the calculated probability
    displayProbability(probability);

    // Offer further exploration
    printf("\nWould you like to run another simulation? (yes/no): ");
    char choice[4];
    scanf("%3s", choice);

    while (choice[0] == 'y' || choice[0] == 'Y') {
        gatherReports(&reports, &totalEvents);
        probability = calculateProbability(reports, totalEvents);
        displayProbability(probability);
        
        printf("\nWould you like to run another simulation? (yes/no): ");
        scanf("%3s", choice);
    }

    printf("🚀 Thanks for using the Alien Invasion Probability Calculator! Stay vigilant! 🌌\n");
    return 0;
}