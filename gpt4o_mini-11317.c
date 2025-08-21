//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100
#define MAX_ALIEN_TYPES 5

// Structure to hold alien data
typedef struct {
    char name[20];
    int sightings;
    float probability;
} Alien;

void initializeAliens(Alien aliens[]) {
    char *alienNames[MAX_ALIEN_TYPES] = {"Zorg", "Blip", "Grax", "Quark", "Vorp"};
    for (int i = 0; i < MAX_ALIEN_TYPES; i++) {
        strcpy(aliens[i].name, alienNames[i]);
        aliens[i].sightings = 0;
        aliens[i].probability = 0.0;
    }
}

void getUserInput(Alien aliens[]) {
    char input[MAX_INPUT];
    int sightings;
    for (int i = 0; i < MAX_ALIEN_TYPES; i++) {
        printf("Enter the number of sightings for %s: ", aliens[i].name);
        fgets(input, MAX_INPUT, stdin);
        sscanf(input, "%d", &sightings);
        aliens[i].sightings = sightings;
    }
}

void calculateProbabilities(Alien aliens[]) {
    int totalSightings = 0;
    for (int i = 0; i < MAX_ALIEN_TYPES; i++) {
        totalSightings += aliens[i].sightings;
    }
    for (int i = 0; i < MAX_ALIEN_TYPES; i++) {
        if (totalSightings > 0) {
            aliens[i].probability = (float)aliens[i].sightings / totalSightings * 100; // converting to percentage
        } else {
            aliens[i].probability = 0.0;
        }
    }
}

void displayProbabilities(Alien aliens[]) {
    printf("\nAlien Invasion Probability Report:\n");
    printf("------------------------------------\n");
    for (int i = 0; i < MAX_ALIEN_TYPES; i++) {
        printf("%s: %.2f%% chance of invasion\n", aliens[i].name, aliens[i].probability);
    }
    printf("------------------------------------\n");
}

void promptForRecalculation() {
    char response;
    printf("Would you like to recalculate probabilities? (y/n) ");
    scanf(" %c", &response);
    getchar(); // to consume the newline character
    if (response == 'y' || response == 'Y') {
        printf("\nReloading alien sightings...\n");
    } else {
        printf("Thank you for using the calculator!\n");
    }
}

int main() {
    Alien aliens[MAX_ALIEN_TYPES];
    initializeAliens(aliens);

    do {
        getUserInput(aliens);
        calculateProbabilities(aliens);
        displayProbabilities(aliens);
        promptForRecalculation();
    } while (getchar() == '\n');
    
    return 0;
}