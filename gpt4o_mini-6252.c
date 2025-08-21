//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_CHAR_LEN 256

// Function prototypes
void generateTheory(char *theory);
void randomizeArray(int *array, int size);
void shuffleString(char *str);

char *subjects[] = {
    "aliens", "government", "celebrities", "global warming", "Big Pharma", 
    "5G technology", "the media", "ancient civilizations", "time travelers", "deep state"
};

char *actions[] = {
    "control", "monitor", "manipulate", "disguise", "expose", 
    "infiltrate", "experiment with", "conspire against", "distract", "capitalize on"
};

char *entities[] = {
    "lizard people", "the Illuminati", "scientists", "the elite", 
    "the UN", "corporations", "the Freemasons", "tech giants", "murder hornets", "the Vatican"
};

char *locations[] = {
    "Area 51", "the Bermuda Triangle", "Mount Olympus", "the Moon", 
    "the Arctic", "the secret base on Mars", "the dark side of the web", "Atlantis", "a secret bunker", "the Matrix"
};

char *consequences[] = {
    "global domination", "mass hysteria", "economic collapse", "a new world order", 
    "the end of freedom", "elimination of privacy", "artificial intelligence takeover", "alien invasion", "mind control", "universal teleportation"
};

// Theory generation function
void generateTheory(char *theory) {
    int i, subjectIndex, actionIndex, entityIndex, locationIndex, consequenceIndex;

    // Randomly select an index from each array
    subjectIndex = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    actionIndex = rand() % (sizeof(actions) / sizeof(actions[0]));
    entityIndex = rand() % (sizeof(entities) / sizeof(entities[0]));
    locationIndex = rand() % (sizeof(locations) / sizeof(locations[0]));
    consequenceIndex = rand() % (sizeof(consequences) / sizeof(consequences[0]));

    // Formulate the conspiracy theory
    snprintf(theory, MAX_CHAR_LEN, "It is said that %s %s %s in %s to achieve %s.", 
             subjects[subjectIndex], actions[actionIndex], entities[entityIndex], 
             locations[locationIndex], consequences[consequenceIndex]);
}

// Main function
int main() {
    srand(time(NULL)); // Seed for randomness
    char theories[MAX_THEORIES][MAX_CHAR_LEN];
  
    printf("Welcome to the Conspiracy Theory Generator!\n\n");
    printf("Generating %d theories for your amusement...\n\n", MAX_THEORIES);

    // Generate multiple theories
    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory(theories[i]);
        printf("Theory #%d: %s\n", i + 1, theories[i]);
    }

    printf("\nRemember, these theories are meant for fun and should not be taken seriously!\n");
  
    return 0;
}