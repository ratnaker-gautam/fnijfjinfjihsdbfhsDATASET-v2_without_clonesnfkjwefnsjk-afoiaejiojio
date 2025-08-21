//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

// Struct to hold components of a conspiracy theory
typedef struct {
    char subject[50];
    char action[50];
    char perpetrator[50];
    char location[50];
    char motivation[50];
} ConspiracyTheory;

// Function to generate a random conspiracy theory
void generateTheory(ConspiracyTheory *theory) {
    const char *subjects[] = {
        "Aliens",
        "Government Officials",
        "Celebrities",
        "Rogue Scientists",
        "Big Corporations",
        "Secret Societies",
        "Artificial Intelligence",
        "Time Travelers",
        "Illuminati",
        "Ancient Civilizations"
    };

    const char *actions[] = {
        "are planning to",
        "are conducting experiments on",
        "are hiding the truth about",
        "are controlling",
        "have created a virus to",
        "want to enslave",
        "are manipulating",
        "are using technology to",
        "are brainwashing",
        "are in cahoots with"
    };

    const char *perpetrators[] = {
        "humans",
        "animals",
        "the media",
        "nature itself",
        "the weather",
        "other dimensions",
        "the internet",
        "dreams",
        "the military",
        "global warming"
    };

    const char *locations[] = {
        "Area 51",
        "the Bermuda Triangle",
        "the Moon",
        "the depths of the ocean",
        "a secret bunker",
        "their headquarters",
        "a shadowy part of the web",
        "a virtual reality",
        "ancient ruins",
        "the Trump Tower"
    };

    const char *motivations[] = {
        "to control the population",
        "to gather resources",
        "to create a new world order",
        "for personal gain",
        "to hide their true agenda",
        "to prevent the rise of humanity",
        "to harvest souls",
        "to manipulate timelines",
        "for financial profit",
        "to acquire ultimate power"
    };

    // Select random components for the conspiracy theory
    strcpy(theory->subject, subjects[rand() % (sizeof(subjects) / sizeof(subjects[0]))]);
    strcpy(theory->action, actions[rand() % (sizeof(actions) / sizeof(actions[0]))]);
    strcpy(theory->perpetrator, perpetrators[rand() % (sizeof(perpetrators) / sizeof(perpetrators[0]))]);
    strcpy(theory->location, locations[rand() % (sizeof(locations) / sizeof(locations[0]))]);
    strcpy(theory->motivation, motivations[rand() % (sizeof(motivations) / sizeof(motivations[0]))]);
}

// Function to print a conspiracy theory
void printTheory(const ConspiracyTheory *theory) {
    printf("Conspiracy Theory:\n");
    printf("%s %s %s %s %s.\n", 
           theory->subject, 
           theory->action, 
           theory->perpetrator, 
           theory->location, 
           theory->motivation);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    ConspiracyTheory theories[MAX_THEORIES];

    // Generate multiple conspiracy theories
    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory(&theories[i]);
    }

    // Print all generated conspiracy theories
    for (int i = 0; i < MAX_THEORIES; i++) {
        printTheory(&theories[i]);
    }

    return 0;
}