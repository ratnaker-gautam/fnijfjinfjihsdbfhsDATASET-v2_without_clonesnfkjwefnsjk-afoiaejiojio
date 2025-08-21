//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LOVE_LEVEL 100
#define MAX_UNIVERSE_DIMENSION 1000

// Function Prototype
double calculateLoveFactor(double love);
double calculateInvasionProbability(double distance, double loveFactor);
void romanticMessage();

// Main function
int main() {
    double love, distance, loveFactor, invasionProbability;

    romanticMessage();
    
    printf("Enter your love level (0-100): ");
    scanf("%lf", &love);

    if (love < 0 || love > MAX_LOVE_LEVEL) {
        printf("Ah, my dear! Love should be between 0 and 100. Please try again.\n");
        return 1;
    }
    
    printf("Now, tell me the distance to the nearest galaxy (in light-years): ");
    scanf("%lf", &distance);

    if (distance <= 0 || distance > MAX_UNIVERSE_DIMENSION) {
        printf("Oh! The distance must be a positive value, a journey through the stars awaits!\n");
        return 1;
    }

    loveFactor = calculateLoveFactor(love);
    invasionProbability = calculateInvasionProbability(distance, loveFactor);

    printf("\nWith a love level of %.2f and a distance of %.2f light-years, the invasion probability is: %.2f%%\n",
            love, distance, invasionProbability);
    
    if (invasionProbability > 50.0) {
        printf("Beware! The cosmic forces are high and might bring uninvited guests!\n");
    } else {
        printf("Fear not! Love seems to be shielding us from alien invasions!\n");
    }

    return 0;
}

// Function to calculate love factor
double calculateLoveFactor(double love) {
    return pow(love / MAX_LOVE_LEVEL, 2);
}

// Function to calculate the invasion probability
double calculateInvasionProbability(double distance, double loveFactor) {
    return loveFactor * (1.0 / (distance + 1)) * 100;
}

// Function to display a romantic message
void romanticMessage() {
    printf("In a world where stardust dances in the breeze,\n");
    printf("And love blooms like a flower, with ease.\n");
    printf("Let our hearts interlace, like galaxies in flight,\n");
    printf("And ponder the beauty of love, under the moonlight.\n\n");
}