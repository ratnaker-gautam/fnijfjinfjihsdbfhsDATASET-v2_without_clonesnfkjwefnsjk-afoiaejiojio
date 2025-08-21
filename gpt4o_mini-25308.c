//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OBSERVATIONS 100
#define MAX_STRING_LENGTH 50

typedef struct {
    char identifier[MAX_STRING_LENGTH];
    float measurement;
} Observation;

void initializeObservations(Observation observations[], int *count) {
    *count = 0;
    for(int i = 0; i < MAX_OBSERVATIONS; i++) {
        snprintf(observations[i].identifier, MAX_STRING_LENGTH, "Obs_%03d", i + 1);
        observations[i].measurement = (rand() % 1000) / 10.0; // Random measurement in range 0-100
    }
    *count = MAX_OBSERVATIONS;
}

int linearSearch(Observation observations[], int count, const char *key) {
    for(int i = 0; i < count; i++) {
        if(strcmp(observations[i].identifier, key) == 0) {
            return i; // Return the index if found
        }
    }
    return -1; // Return -1 if not found
}

void displayObservation(const Observation *observation) {
    printf("Identifier: %s, Measurement: %.2f\n", observation->identifier, observation->measurement);
}

void displayObservations(Observation observations[], int count) {
    printf("Observations:\n");
    for(int i = 0; i < count; i++) {
        displayObservation(&observations[i]);
    }
}

void saveToFile(Observation observations[], int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Error opening file!\n");
        return;
    }
    for(int i = 0; i < count; i++) {
        fprintf(file, "%s,%.2f\n", observations[i].identifier, observations[i].measurement);
    }
    fclose(file);
}

void loadFromFile(Observation observations[], int *count, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file!\n");
        return;
    }
    char line[256];
    *count = 0;
    while (fgets(line, sizeof(line), file) && *count < MAX_OBSERVATIONS) {
        sscanf(line, "%[^,],%f", observations[*count].identifier, &observations[*count].measurement);
        (*count)++;
    }
    fclose(file);
}

void searchAndDisplay(Observation observations[], int count) {
    char key[MAX_STRING_LENGTH];
    printf("Enter the observation identifier to search: ");
    scanf("%s", key);

    int index = linearSearch(observations, count, key);
    if(index != -1) {
        printf("Observation found:\n");
        displayObservation(&observations[index]);
    } else {
        printf("Observation with identifier '%s' not found!\n", key);
    }
}

int main() {
    Observation observations[MAX_OBSERVATIONS];
    int count;

    srand((unsigned) time(NULL)); // Seed for random number generation
    initializeObservations(observations, &count);

    printf("Initial Observations:\n");
    displayObservations(observations, count);

    const char *filename = "observations.txt";
    saveToFile(observations, count, filename);
    printf("Observations saved to '%s'.\n", filename);

    Observation loadedObservations[MAX_OBSERVATIONS];
    int loadedCount;
    loadFromFile(loadedObservations, &loadedCount, filename);
    
    printf("\nLoaded Observations from file:\n");
    displayObservations(loadedObservations, loadedCount);

    searchAndDisplay(loadedObservations, loadedCount);

    return 0;
}