//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_REGIONS 10
#define NUM_OBSERVATIONS 100

typedef struct {
    double probability;
    int reports;
} Region;

Region regions[NUM_REGIONS];

void initializeRegions() {
    for (int i = 0; i < NUM_REGIONS; i++) {
        regions[i].probability = (double)(rand() % 101) / 100; // probability between 0.0 and 1.0
        regions[i].reports = 0;
    }
}

void collectReports() {
    for (int i = 0; i < NUM_OBSERVATIONS; i++) {
        int regionId = rand() % NUM_REGIONS;
        regions[regionId].reports++;
    }
}

void calculateProbabilities() {
    for (int i = 0; i < NUM_REGIONS; i++) {
        if (regions[i].reports > 0) {
            regions[i].probability = (double) regions[i].reports / NUM_OBSERVATIONS;
        }
    }
}

void displayProbabilities() {
    printf("Invasion Probability per Region:\n");
    for (int i = 0; i < NUM_REGIONS; i++) {
        printf("Region %d: Probability = %.2f, Reports = %d\n", i + 1, regions[i].probability, regions[i].reports);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    initializeRegions();
    collectReports();
    calculateProbabilities();
    displayProbabilities();

    return 0;
}