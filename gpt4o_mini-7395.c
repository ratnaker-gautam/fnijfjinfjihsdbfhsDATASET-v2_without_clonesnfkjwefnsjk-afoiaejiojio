//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_STATEMENTS 10
#define MAX_CHAR_LENGTH 100

// Define a structure to hold a conspiracy theory
typedef struct {
    char *theory;
    char *statements[MAX_STATEMENTS];
} ConspiracyTheory;

// Function declarations
void generateConspiracyTheory(ConspiracyTheory *ct);
void printConspiracyTheory(ConspiracyTheory *ct);
void randomizeStatements(ConspiracyTheory *ct);
const char* getRandomEvent();
const char* getRandomEntity();
const char* getRandomElement();

char *events[] = {
    "aliens controlling the media",
    "Bigfoot sabotaging evidence",
    "the moon landing being staged",
    "lizard people infiltrating government",
    "robots taking over the economy",
    "fluoridation of water controlling minds",
    "the pyramids built by extraterrestrials",
    "COVID-19 being a hoax for population control",
    "time travelers altering history",
    "the earth being flat to hide the truth"
};

char *entities[] = {
    "NASA",
    "Hollywood",
    "the Illuminati",
    "the Bermuda Triangle",
    "the Freemasons",
    "Big Pharma",
    "Social Media Giants",
    "Ancient Aliens",
    "Cryptocurrency Investors",
    "Undercover Agents"
};

char *elements[] = {
    "cats hidden in secret governments",
    "unicorns plotting against humans",
    "spies disguised as ordinary citizens",
    "mermaids controlling the oceans",
    "toasters that spy on conversations",
    "trees gathering cybersecurity data",
    "fidget spinners being advanced tech",
    "balloons used for global surveillance",
    "coffee being a mind control tool",
    "clouds covering alien spacecrafts"
};

// Function to generate a new conspiracy theory
void generateConspiracyTheory(ConspiracyTheory *ct) {
    ct->theory = (char *)malloc(MAX_CHAR_LENGTH * sizeof(char));
    
    // Randomly select a main theory from the events
    sprintf(ct->theory, "The theory that %s is not only a theory but a truth.", getRandomEvent());

    // Randomize additional statements
    randomizeStatements(ct);
}

// Function to print the conspiracy theory
void printConspiracyTheory(ConspiracyTheory *ct) {
    printf("\n🌍 🚨 Conspiracy Theory 🚨 🌍\n");
    printf("%s\n", ct->theory);
    for (int i = 0; i < MAX_STATEMENTS; i++) {
        printf("- %s\n", ct->statements[i]);
    }
    printf("🧐 Let's unveil the truth! 🧐\n");
}

// Generate random statements
void randomizeStatements(ConspiracyTheory *ct) {
    for (int i = 0; i < MAX_STATEMENTS; i++) {
        ct->statements[i] = (char *)malloc(MAX_CHAR_LENGTH * sizeof(char));
        sprintf(ct->statements[i], "This involves %s and %s which proves the existence of %s.", 
                getRandomEntity(), 
                getRandomElement(), 
                getRandomElement());
    }
}

// Function to get a random event
const char* getRandomEvent() {
    return events[rand() % 10];
}

// Function to get a random entity
const char* getRandomEntity() {
    return entities[rand() % 10];
}

// Function to get a random element
const char* getRandomElement() {
    return elements[rand() % 10];
}

int main() {
    srand(time(NULL)); // Seed for randomness
    ConspiracyTheory ct;

    for (int i = 0; i < MAX_THEORIES; i++) {
        generateConspiracyTheory(&ct);
        printConspiracyTheory(&ct);
        
        // Free allocated memory
        free(ct.theory);
        for (int j = 0; j < MAX_STATEMENTS; j++) {
            free(ct.statements[j]);
        }

        printf("\n---------------------------------------\n");
    }

    return 0;
}