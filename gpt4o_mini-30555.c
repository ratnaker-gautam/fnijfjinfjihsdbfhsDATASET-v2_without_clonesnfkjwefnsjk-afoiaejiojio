//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_ELEMENTS 5
#define BUFFER_SIZE 256

// Struct to hold conspiracy theory components
typedef struct {
    const char *subjects[MAX_ELEMENTS];
    const char *verbs[MAX_ELEMENTS];
    const char *objects[MAX_ELEMENTS];
} TheoryComponents;

// Function to initialize components of the conspiracy theories
void initializeComponents(TheoryComponents *components) {
    components->subjects[0] = "aliens";
    components->subjects[1] = "government officials";
    components->subjects[2] = "the Illuminati";
    components->subjects[3] = "big corporations";
    components->subjects[4] = "celebrity figures";
    
    components->verbs[0] = "control";
    components->verbs[1] = "monitor";
    components->verbs[2] = "manipulate";
    components->verbs[3] = "abduct";
    components->verbs[4] = "infiltrate";
    
    components->objects[0] = "the moon landing";
    components->objects[1] = "our food supply";
    components->objects[2] = "the weather";
    components->objects[3] = "social media";
    components->objects[4] = "television broadcasts";
}

// Function to generate a random conspiracy theory
void generateConspiracyTheory(TheoryComponents *components) {
    int subjectIdx, verbIdx, objectIdx;

    // Generate random indices for each component
    subjectIdx = rand() % MAX_ELEMENTS;
    verbIdx = rand() % MAX_ELEMENTS;
    objectIdx = rand() % MAX_ELEMENTS;

    // Create a conspiracy theory
    printf("Theory #%d: %s %s %s!\n",
           rand() % 1000, 
           components->subjects[subjectIdx],
           components->verbs[verbIdx],
           components->objects[objectIdx]);
}

// Function to run the conspiracy theory generator
void runConspiracyTheoryGenerator() {
    TheoryComponents components;

    initializeComponents(&components);

    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Press Enter to generate a random conspiracy theory.\n");
    
    // Loop to allow multiple theories to be generated
    while (1) {
        getchar(); // wait for user to press Enter
        generateConspiracyTheory(&components);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Run the conspiracy theory generator
    runConspiracyTheoryGenerator();
    return 0;
}