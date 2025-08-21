//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the distance between two points
double calculateDistance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to find the suspect based on distance
void findSuspect(double distance) {
    if (distance <= 5.0) {
        printf("The suspect was spotted nearby. Watch out!\n");
    } else if (distance <= 15.0) {
        printf("The suspect is at a moderate distance. Proceed cautiously!\n");
    } else {
        printf("The suspect is far away. You’re safe for now.\n");
    }
}

int main() {
    printf("Welcome, dear detective, to the case of the missing emerald!\n");
    printf("As you analyze the crime scene, you find two main locations to survey:\n");
    printf("1. The Library (Coordinates: (2, 3))\n");
    printf("2. The Garden (Coordinates: (10, 12))\n");
    
    double libX = 2.0, libY = 3.0;
    double gardenX = 10.0, gardenY = 12.0;

    // Points for the suspect's last known location
    double suspectX, suspectY;
    printf("Please enter the suspect's last known coordinates (x y): ");
    scanf("%lf %lf", &suspectX, &suspectY);

    // Calculate distances to both locations from the suspect
    double distanceToLibrary = calculateDistance(suspectX, suspectY, libX, libY);
    double distanceToGarden = calculateDistance(suspectX, suspectY, gardenX, gardenY);

    printf("Distance from the suspect to the Library: %.2f units\n", distanceToLibrary);
    printf("Distance from the suspect to the Garden: %.2f units\n", distanceToGarden);

    // Identify potential danger signs based on distance
    printf("\nAnalyzing the distances...\n");
    findSuspect(distanceToLibrary);
    findSuspect(distanceToGarden);

    // Generate a mathematical challenge
    printf("\nNow, dear Watson, here’s a conundrum for you:\n");
    printf("If the emerald has a value of $2000 and the distance from the library to the garden is %.2f units,\n", 
           calculateDistance(libX, libY, gardenX, gardenY));
    printf("What is the value of the emerald per unit distance?\n");

    double valuePerUnitDistance = 2000 / calculateDistance(libX, libY, gardenX, gardenY);
    printf("Calculate the value per unit distance: $2000 / %.2f = $%.2f\n", 
            calculateDistance(libX, libY, gardenX, gardenY), valuePerUnitDistance);
    
    // Ask user to guess the value per unit distance
    double userGuess;
    printf("What’s your guess for the value per unit distance? Enter your answer: ");
    scanf("%lf", &userGuess);

    if (fabs(userGuess - valuePerUnitDistance) < 1e-2) {
        printf("A splendid deduction, Watson! You have arrived at the correct value.\n");
    } else {
        printf("Oh dear! The correct value was $%.2f. Better luck next time!\n", valuePerUnitDistance);
    }

    printf("The investigation continues. Your keen mathematical skills will aid us in further unraveling the mystery!\n");

    return 0;
}