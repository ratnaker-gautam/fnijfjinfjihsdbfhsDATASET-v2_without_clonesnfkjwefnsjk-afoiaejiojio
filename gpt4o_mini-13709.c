//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BASE_PROBABILITY 0.01
#define MAX_EVENT_IMPACT 0.3
#define NUM_FACTORS 3

typedef struct {
    char *factor_name;
    float impact;
} ProbabilityFactor;

void displayFactors(ProbabilityFactor factors[], int size) {
    printf("Factors affecting alien invasion probability:\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s (Impact: %.2f)\n", i + 1, factors[i].factor_name, factors[i].impact);
    }
}

float calculateTotalImpact(ProbabilityFactor factors[], int size) {
    float totalImpact = 0.0;
    for (int i = 0; i < size; i++) {
        totalImpact += factors[i].impact;
    }
    return totalImpact > MAX_EVENT_IMPACT ? MAX_EVENT_IMPACT : totalImpact; // cap at MAX_EVENT_IMPACT
}

float calculateInvasionProbability(float baseProbability, float totalImpact) {
    return baseProbability + totalImpact;
}

void randomEventImpact(ProbabilityFactor *factor) {
    int randEffect = rand() % 11; // Random number between 0 and 10
    factor->impact = (float)randEffect / 100; // Convert to effect between 0.0 and 0.1
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    ProbabilityFactor factors[NUM_FACTORS] = {
        {"Global Warming", 0.05},
        {"Technological Advancements", 0.04},
        {"Increased UFO Sightings", 0.03}
    };

    // Displaying the factors
    displayFactors(factors, NUM_FACTORS);

    // Random impact adjustment
    for (int i = 0; i < NUM_FACTORS; i++) {
        randomEventImpact(&factors[i]);
    }

    printf("\nAfter random events adjustment:\n");
    displayFactors(factors, NUM_FACTORS);

    // Calculate total impact from factors and final invasion probability
    float totalImpact = calculateTotalImpact(factors, NUM_FACTORS);
    float invasionProbability = calculateInvasionProbability(BASE_PROBABILITY, totalImpact);

    // Displaying final calculated probability
    printf("\nCalculated Probability of Alien Invasion: %.2f%%\n", invasionProbability * 100);

    // Decision based on calculated invasion probability
    if (invasionProbability > 0.05) {
        printf("Warning: High probability of alien invasion! Prepare your defenses!\n");
    } else {
        printf("Safely cruising through the galaxy. No immediate threat detected.\n");
    }

    return 0;
}