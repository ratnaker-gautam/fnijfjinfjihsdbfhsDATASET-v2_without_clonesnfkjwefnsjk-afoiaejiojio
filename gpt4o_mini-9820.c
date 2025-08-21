//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_ELEMENTS 5
#define MAX_PHRASE_LENGTH 256

char *subjects[] = {
    "the government", 
    "big corporations", 
    "aliens", 
    "the Illuminati", 
    "scientists"
};

char *verbs[] = {
    "are controlling", 
    "have infiltrated", 
    "are hiding", 
    "are experimenting with", 
    "are planning"
};

char *objects[] = {
    "the weather", 
    "televisions", 
    "our minds", 
    "the internet", 
    "the drug market"
};

char *adjectives[] = {
    "secretly", 
    "subtly", 
    "insidiously", 
    "openly", 
    "clandestinely"
};

char *locations[] = {
    "in underground labs", 
    "in plain sight", 
    "at Area 51", 
    "in the heart of Silicon Valley", 
    "within the halls of Congress"
};

// Function to randomly select an element from an array of strings
char* getRandomElement(char **array, int size) {
    return array[rand() % size];
}

// Function to construct a conspiracy theory
void constructTheory(char *theory) {
    sprintf(theory, "%s %s %s %s %s.", 
            getRandomElement(subjects, MAX_ELEMENTS), 
            getRandomElement(verbs, MAX_ELEMENTS), 
            getRandomElement(adjectives, MAX_ELEMENTS), 
            getRandomElement(objects, MAX_ELEMENTS), 
            getRandomElement(locations, MAX_ELEMENTS));
}

int main() {
    srand(time(NULL)); // Seed for randomness
    char theory[MAX_PHRASE_LENGTH];

    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("A la Sherlock Holmes, here are your unique conspiracy theories:\n\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        constructTheory(theory);
        printf("Theory %d: %s\n", i + 1, theory);
    }

    printf("\nRemember, nothing is as it seems. The truth lies beyond the veil!\n");
    return 0;
}