//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

// Structure to hold a conspiracy theory
typedef struct {
    char description[MAX_LENGTH];
    char source[MAX_LENGTH];
} ConspiracyTheory;

// Function to generate a random integer in a given range
int randomInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to initialize a list of conspiracy theories
void initTheories(ConspiracyTheory theories[]) {
    strcpy(theories[0].description, "The moon landing was staged and filmed in a Hollywood basement.");
    strcpy(theories[0].source, "Anonymous whistleblower from NASA.");

    strcpy(theories[1].description, "Birds are actually government drones used for surveillance.");
    strcpy(theories[1].source, "Classified document leaked from the Pentagon.");

    strcpy(theories[2].description, "Elvis Presley faked his death and lives in a secret city.");
    strcpy(theories[2].source, "Interview with a former FBI agent.");

    strcpy(theories[3].description, "The earth is flat, and scientists are part of a cover-up.");
    strcpy(theories[3].source, "Flat Earth Society founder.");

    strcpy(theories[4].description, "Aliens are abducting cows to create a new breed of superfood.");
    strcpy(theories[4].source, "Confidential report from the agriculture department.");

    strcpy(theories[5].description, "Time travel exists, and the government has a secret time machine.");
    strcpy(theories[5].source, "Memo from a time-traveling agent.");

    strcpy(theories[6].description, "The Internet is a facade created to control human minds.");
    strncpy(theories[6].source, "Ex-employee of a tech giant.", MAX_LENGTH - 1);
    theories[6].source[MAX_LENGTH - 1] = 0; // Ensure null-termination

    strcpy(theories[7].description, "Reptilian aliens inhabit Earth disguised as world leaders.");
    strcpy(theories[7].source, "Documentary by an ex-government agent.");

    strcpy(theories[8].description, "All major historical events are orchestrated by a shadowy elite.");
    strcpy(theories[8].source, "Research by an underground historian.");

    strcpy(theories[9].description, "The human brain has chips implanted by the pharmaceutical companies.");
    strcpy(theories[9].source, "Whistleblower from a major pharmaceutical firm.");
}

// Function to pick a random conspiracy theory
ConspiracyTheory getRandomTheory(ConspiracyTheory theories[]) {
    int index = randomInt(0, MAX_THEORIES - 1);
    return theories[index];
}

// Function to display the conspiracy theory
void displayTheory(ConspiracyTheory theory) {
    printf("Conspiracy Theory: %s\n", theory.description);
    printf("Source: %s\n\n", theory.source);
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Initialize theories
    ConspiracyTheory theories[MAX_THEORIES];
    initTheories(theories);

    // Display random conspiracy theories
    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("------------------------------------------------\n");

    for (int i = 0; i < 5; i++) {
        ConspiracyTheory theory = getRandomTheory(theories);
        displayTheory(theory);
    }

    printf("------------------------------------------------\n");
    printf("Thank you for using the Conspiracy Theory Generator!\n");

    return 0;
}