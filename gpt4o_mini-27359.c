//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_UFO_SIGHTINGS 100
#define MAX_RANDOM_EVENT 10000

typedef struct {
    int year;
    int month;
    int day;
} Date;

typedef struct {
    Date date;
    int sightingCount;
} UFO_Sighting;

void generateRandomDate(Date *date) {
    date->year = rand() % 22 + 2000; // Random year between 2000 and 2021
    date->month = rand() % 12 + 1;    // Random month between 1 and 12
    date->day = rand() % 28 + 1;      // Random day, up to 28 days to avoid overflow
}

void calculateAlienInvasionProbability(UFO_Sighting sightings[], int count) {
    int totalSightings = 0;
    for (int i = 0; i < count; i++) {
        totalSightings += sightings[i].sightingCount;
    }
    
    double likelihood = (double)totalSightings / (MAX_RANDOM_EVENT);
    printf("Total UFO sightings recorded: %d\n", totalSightings);
    printf("Estimated probability of an alien invasion based on sightings: %.2f%%\n", likelihood * 100);
}

void simulateUfoSightings(UFO_Sighting sightings[], int *count) {
    *count = rand() % (MAX_UFO_SIGHTINGS + 1); // Random number of sightings up to MAX_UFO_SIGHTINGS
    for (int i = 0; i < *count; i++) {
        generateRandomDate(&sightings[i].date);
        sightings[i].sightingCount = rand() % 10 + 1; // Random sightings between 1 and 10 per day
    }
}

void printSightingsDetails(UFO_Sighting sightings[], int count) {
    printf("Detailed UFO Sightings:\n");
    printf("Date       | Sightings\n");
    printf("------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%02d/%02d/%d | %d\n", sightings[i].date.day, sightings[i].date.month, sightings[i].date.year, sightings[i].sightingCount);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    UFO_Sighting sightings[MAX_UFO_SIGHTINGS];
    int count = 0;

    simulateUfoSightings(sightings, &count);
    printSightingsDetails(sightings, count);
    calculateAlienInvasionProbability(sightings, count);

    return 0;
}