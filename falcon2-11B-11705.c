//Falcon2-11B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate the probability of an alien invasion
double calculateProbability(int planetSize, int numMoons, int sunStrength, int ageOfUniverse) {
    // Calculate the distance from the sun to the planet
    double distance = ((double)planetSize / (double)numMoons) * PI;
    
    // Calculate the probability based on the distance, sun strength, and age of the universe
    double prob = exp(-((double)sunStrength / (double)ageOfUniverse) * distance);
    
    // Return the probability
    return prob;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Input the size of the planet, number of moons, sun strength, and age of the universe
    int planetSize, numMoons, sunStrength, ageOfUniverse;
    printf("Enter the size of the planet: ");
    scanf("%d", &planetSize);
    printf("Enter the number of moons: ");
    scanf("%d", &numMoons);
    printf("Enter the strength of the sun: ");
    scanf("%d", &sunStrength);
    printf("Enter the age of the universe: ");
    scanf("%d", &ageOfUniverse);
    
    // Calculate the probability of an alien invasion
    double prob = calculateProbability(planetSize, numMoons, sunStrength, ageOfUniverse);
    
    // Output the probability and the result of the invasion
    printf("The probability of an alien invasion is %.2f.\n", prob);
    
    // Simulate the invasion using a random number generator
    int randomNumber = rand() % 100;
    
    // Output the result of the invasion based on the random number
    if (randomNumber < prob) {
        printf("The aliens have invaded!\n");
    } else {
        printf("The aliens have been defeated!\n");
    }
    
    // Return 0 to indicate successful program execution
    return 0;
}