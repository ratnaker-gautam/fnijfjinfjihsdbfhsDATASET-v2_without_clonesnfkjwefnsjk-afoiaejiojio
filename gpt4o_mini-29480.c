//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACIES 10
#define MAX_ELEMENTS 5
#define MAX_LENGTH 100

// Structure to hold a conspiracy theory
typedef struct {
    char *elements[MAX_ELEMENTS];
    char *conclusion;
} ConspiracyTheory;

// Function prototypes
void generateConspiracy(ConspiracyTheory *theory);
void printConspiracy(ConspiracyTheory theory);
void initializeTheories(ConspiracyTheory theories[]);
void cleanup(ConspiracyTheory theories[]);

const char *subjects[] = {
    "aliens", 
    "the government", 
    "big pharma", 
    "secret societies", 
    "the media", 
    "GMO plants", 
    "celebrities", 
    "the Illuminati", 
    "artificial intelligence", 
    "time travelers"
};

const char *actions[] = {
    "are controlling", 
    "secretly experiment on", 
    "manipulate", 
    "monitor", 
    "distract the public from", 
    "hide the truth about", 
    "are planning to normalize", 
    "influence heavily", 
    "silence dissent against", 
    "leak false information about"
};

const char *objects[] = {
    "the weather", 
    "our minds", 
    "the internet", 
    "vaccines", 
    "food supply", 
    "elections", 
    "historical events", 
    "healthcare costs", 
    "the education system", 
    "our dreams"
};

const char *conclusions[] = {
    "to keep us in a state of confusion.",
    "to ensure they stay in control.",
    "to create chaos and distraction.",
    "to suppress knowledge.",
    "to gain more power over us.",
    "to prepare for the next phase of domination.",
    "to profit from our ignorance.",
    "to distract us from the real issues.",
    "to enforce their agenda globally.",
    "to establish a new world order."
};

void generateConspiracy(ConspiracyTheory *theory) {
    for(int i = 0; i < MAX_ELEMENTS; i++) {
        int randomSubject = rand() % (sizeof(subjects) / sizeof(subjects[0]));
        int randomAction = rand() % (sizeof(actions) / sizeof(actions[0]));
        int randomObject = rand() % (sizeof(objects) / sizeof(objects[0]));

        theory->elements[i] = (char *)malloc(MAX_LENGTH);
        snprintf(theory->elements[i], MAX_LENGTH, "%s %s %s", subjects[randomSubject], actions[randomAction], objects[randomObject]);
    }

    theory->conclusion = conclusions[rand() % (sizeof(conclusions) / sizeof(conclusions[0]))];
}

void printConspiracy(ConspiracyTheory theory) {
    printf("Conspiracy Theory:\n");
    for(int i = 0; i < MAX_ELEMENTS; i++) {
        if (theory.elements[i] != NULL) {
            printf(" - %s\n", theory.elements[i]);
        }
    }
    printf("Conclusion: %s\n", theory.conclusion);
    printf("\n");
}

void initializeTheories(ConspiracyTheory theories[]) {
    for(int i = 0; i < MAX_CONSPIRACIES; i++) {
        generateConspiracy(&theories[i]);
    }
}

void cleanup(ConspiracyTheory theories[]) {
    for(int i = 0; i < MAX_CONSPIRACIES; i++) {
        for(int j = 0; j < MAX_ELEMENTS; j++) {
            if(theories[i].elements[j] != NULL) {
                free(theories[i].elements[j]);
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    ConspiracyTheory theories[MAX_CONSPIRACIES];
    
    initializeTheories(theories);

    for(int i = 0; i < MAX_CONSPIRACIES; i++) {
        printConspiracy(theories[i]);
    }

    cleanup(theories); // Free allocated memory

    return 0;
}