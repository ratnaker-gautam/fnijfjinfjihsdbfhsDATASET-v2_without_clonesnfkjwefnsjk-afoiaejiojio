//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FACTORS 10
#define MAX_ENV_FACTORS 5
#define MAX_SOC_FACTORS 5

typedef struct {
    char *name;
    int weight;
} Factor;

typedef struct {
    Factor envFactors[MAX_ENV_FACTORS];
    Factor socFactors[MAX_SOC_FACTORS];
    int numEnvFactors;
    int numSocFactors;
} InvasionMetrics;

void initFactors(InvasionMetrics *metrics) {
    // Initialize environmental factors
    metrics->envFactors[0] = (Factor){"Atmospheric Disturbance", 10};
    metrics->envFactors[1] = (Factor){"Increased Radiation", 8};
    metrics->envFactors[2] = (Factor){"Artificial Intelligence Failure", 7};
    metrics->envFactors[3] = (Factor){"Global Warming", 6};
    metrics->envFactors[4] = (Factor){"Ecosystem Damage", 5};
    metrics->numEnvFactors = 5;

    // Initialize social factors
    metrics->socFactors[0] = (Factor){"Societal Dystopia", 10};
    metrics->socFactors[1] = (Factor){"Ubiquitous Surveillance", 8};
    metrics->socFactors[2] = (Factor){"Mass Discontent", 7};
    metrics->socFactors[3] = (Factor){"Rogue AI Unleashed", 9};
    metrics->socFactors[4] = (Factor){"Technological Obsession", 6};
    metrics->numSocFactors = 5;
}

int calculateInvasionProbability(InvasionMetrics *metrics) {
    int totalScore = 0;

    // Calculate total score from environmental factors
    for (int i = 0; i < metrics->numEnvFactors; i++) {
        totalScore += metrics->envFactors[i].weight * (rand() % 2); // Randomly include factor
    }

    // Calculate total score from social factors
    for (int i = 0; i < metrics->numSocFactors; i++) {
        totalScore += metrics->socFactors[i].weight * (rand() % 2); // Randomly include factor
    }

    // The invasion probability is computed as a function of total score
    // assuming a maximum potential score
    return (totalScore * 100) / ((metrics->numEnvFactors + metrics->numSocFactors) * 10);
}

void displayProbability(int probability) {
    printf("=== ALIEN INVASION PROBABILITY CALCULATOR ===\n");
    printf("The calculated probability of an alien invasion is: %d%%\n", probability);
    
    if(probability > 70) {
        printf("Warning: High Probability! Prepare for contact!\n");
        printf("Recommendations: Fortify your defenses, gather intel, and trust no one.\n");
    } else if(probability > 40) {
        printf("Moderate Risk: Stay Vigilant!\n");
        printf("Recommendations: Monitor communication, keep your technology updated.\n");
    } else {
        printf("Low Probability: Humanity Safe… for now.\n");
        printf("Recommendations: Live life, enjoy the neon glow, and keep dreaming.\n");
    }
    printf("==============================================\n\n");
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    InvasionMetrics metrics;
    initFactors(&metrics);

    printf("Initializing Alien Invasion Probability Calculator...\n");
    printf("Aggregating data from the neon-lit streets and shadowy networks...\n\n");

    int probability = calculateInvasionProbability(&metrics);
    displayProbability(probability);
    
    return 0;
}