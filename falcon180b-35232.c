//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DIMENSIONS 100
#define MAX_INVASIONS 1000

// Struct to hold invasion data
typedef struct {
    int num_invaders;
    int invasion_year;
} Invasion;

// Function prototypes
void generateInvasions(Invasion invasions[]);
int getRandomInt(int min, int max);
double getProbability(Invasion invasions[], int num_invasions, int num_years);

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Get user input for number of dimensions and number of years to simulate
    int num_dimensions = getRandomInt(1, MAX_DIMENSIONS);
    int num_years = getRandomInt(1, MAX_INVASIONS);

    // Initialize invasion data
    Invasion invasions[MAX_INVASIONS];
    int num_invasions = 0;

    // Generate invasion data
    generateInvasions(invasions);
    num_invasions = getRandomInt(1, MAX_INVASIONS);

    // Calculate and display probability of alien invasion
    double probability = getProbability(invasions, num_invasions, num_years);
    printf("The probability of an alien invasion in %d dimensions over the next %d years is %.2f%%\n", num_dimensions, num_years, probability);

    return 0;
}

// Generates random invasion data
void generateInvasions(Invasion invasions[]) {
    for (int i = 0; i < MAX_INVASIONS; i++) {
        invasions[i].num_invaders = getRandomInt(1, 10000);
        invasions[i].invasion_year = getRandomInt(1, MAX_INVASIONS);
    }
}

// Returns a random integer between min and max (inclusive)
int getRandomInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Calculates the probability of an alien invasion
double getProbability(Invasion invasions[], int num_invasions, int num_years) {
    int num_successful_invasions = 0;

    // Loop through invasion data and count successful invasions
    for (int i = 0; i < num_invasions; i++) {
        if (invasions[i].invasion_year <= num_years) {
            num_successful_invasions++;
        }
    }

    double probability = (double)num_successful_invasions / num_invasions * 100;

    return probability;
}