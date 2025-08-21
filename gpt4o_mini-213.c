//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define constants for conspiracy components
#define NUM_ACTORS 5
#define NUM_SITUATIONS 5
#define NUM_LOCATIONS 5
#define NUM_CONCEPTS 5

// Define arrays to hold different conspiracy elements
const char* actors[NUM_ACTORS] = {
    "aliens",
    "the government",
    "big pharma",
    "the Illuminati",
    "time travelers"
};

const char* situations[NUM_SITUATIONS] = {
    "manipulating the weather",
    "hiding ancient knowledge",
    "creating mind control devices",
    "observing us through our devices",
    "stealing our dreams"
};

const char* locations[NUM_LOCATIONS] = {
    "Area 51",
    "the Bermuda Triangle",
    "the moon base",
    "Antarctica",
    "the Bermuda Triangle"
};

const char* concepts[NUM_CONCEPTS] = {
    "free will",
    "the simulation theory",
    "quantum entanglement",
    "parallel universes",
    "the Mandela effect"
};

// Function to generate a random index for arrays
int getRandomIndex(int numElements) {
    return rand() % numElements;
}

// Function to generate a unique conspiracy theory
void generateConspiracyTheory() {
    int actorIndex = getRandomIndex(NUM_ACTORS);
    int situationIndex = getRandomIndex(NUM_SITUATIONS);
    int locationIndex = getRandomIndex(NUM_LOCATIONS);
    int conceptIndex = getRandomIndex(NUM_CONCEPTS);
    
    printf("Conspiracy Theory:\n");
    printf("Did you know that %s are %s at %s?\n", 
        actors[actorIndex], 
        situations[situationIndex], 
        locations[locationIndex]);
    printf("This is all tied to the idea of %s!\n", 
        concepts[conceptIndex]);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Display a title
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating a wild conspiracy theory...\n\n");

    // Generate several theories
    for (int i = 0; i < 5; i++) {
        generateConspiracyTheory();
        printf("\n");
    }

    // Display exit message
    printf("Remember, stay curious and keep questioning everything!\n");
    return 0;
}