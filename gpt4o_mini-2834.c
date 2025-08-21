//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 200

// Structure to hold conspiracy theories
typedef struct {
    char description[MAX_LENGTH];
} ConspiracyTheory;

// Function declarations
void generateTheories(ConspiracyTheory theories[]);
void displayRandomTheory(ConspiracyTheory theories[], int numberOfTheories);
char* getRandomElement(char* array[], int size);

int main() {
    srand(time(NULL)); // Seed the random number generator

    ConspiracyTheory theories[MAX_THEORIES];
    generateTheories(theories);

    // Display a random conspiracy theory
    displayRandomTheory(theories, MAX_THEORIES);

    return 0;
}

void generateTheories(ConspiracyTheory theories[]) {
    char* subjects[] = {
        "aliens",
        "government",
        "celebrities",
        "the moon landing",
        "the internet",
        "big pharma",
        "ancient civilizations",
        "global warming",
        "time travel",
        "secret societies"
    };

    char* actions[] = {
        "are faking",
        "are hiding",
        "control",
        "know the truth about",
        "brought back",
        "are collaborating with",
        "have been manipulating",
        "are responsible for",
        "desire to distract from",
        "created to deceive"
    };

    char* impacts[] = {
        "to control our minds.",
        "to distract us from the real issues.",
        "to keep the masses in check.",
        "in order to maintain their power.",
        "for global domination.",
        "to alter human DNA.",
        "for a population reduction plan.",
        "to manipulate our economy.",
        "for secret weapon development.",
        "to hide their extraterrestrial agenda."
    };

    for (int i = 0; i < MAX_THEORIES; i++) {
        // Create a random conspiracy theory
        snprintf(theories[i].description, MAX_LENGTH, 
            "It is believed that %s %s %s", 
            getRandomElement(subjects, sizeof(subjects) / sizeof(subjects[0])),
            getRandomElement(actions, sizeof(actions) / sizeof(actions[0])),
            getRandomElement(impacts, sizeof(impacts) / sizeof(impacts[0]))
        );
    }
}

char* getRandomElement(char* array[], int size) {
    return array[rand() % size];
}

void displayRandomTheory(ConspiracyTheory theories[], int numberOfTheories) {
    int index = rand() % numberOfTheories; // Pick a random index
    printf("Random Conspiracy Theory:\n%s\n", theories[index].description);
}