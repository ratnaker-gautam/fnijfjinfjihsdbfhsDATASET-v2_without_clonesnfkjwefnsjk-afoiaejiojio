//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 256
#define CONSPIRACY_COUNT 5
#define SUBJECT_COUNT 5
#define EVENT_COUNT 5
#define ENTITY_COUNT 5

// Function to generate a random index
int getRandomIndex(int max) {
    return rand() % max;
}

// Array of subjects for conspiracy theories
const char* subjects[SUBJECT_COUNT] = {
    "the government",
    "aliens",
    "the media",
    "celebrities",
    "big corporations"
};

// Array of events for conspiracy theories
const char* events[EVENT_COUNT] = {
    "the moon landing",
    "the assassination of JFK",
    "the 9/11 attacks",
    "Covid-19",
    "the lost city of Atlantis"
};

// Array of entities involved in conspiracies
const char* entities[ENTITY_COUNT] = {
    "secret societies",
    "the Illuminati",
    "the Freemasons",
    "the New World Order",
    "time travelers"
};

// Array of crafted endings
const char* endings[CONSPIRACY_COUNT] = {
    "To protect the secrets of their existence.",
    "To distract the public from the truth.",
    "Because they fear the awakening of humanity.",
    "In order to control the population's thoughts and beliefs.",
    "To maintain power over the masses."
};

// Function to generate a conspiracy theory
void generateConspiracyTheory(char* theory) {
    // Randomly select parts of the conspiracy
    const char* subject = subjects[getRandomIndex(SUBJECT_COUNT)];
    const char* event = events[getRandomIndex(EVENT_COUNT)];
    const char* entity = entities[getRandomIndex(ENTITY_COUNT)];
    const char* ending = endings[getRandomIndex(CONSPIRACY_COUNT)];

    // Construct the conspiracy theory
    snprintf(theory, MAX_LENGTH,
             "It's been revealed that %s orchestrated %s. "
             "The role of %s in this event is crucial. %s",
             subject, event, entity, ending);
}

// A simple function to display the title
void displayTitle() {
    printf("*****************************\n");
    printf("   Random Conspiracy Theory Generator\n");
    printf("*****************************\n\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Display the program title
    displayTitle();

    // Generate and display conspiracy theories
    for (int i = 0; i < 5; i++) {
        char theory[MAX_LENGTH];
        generateConspiracyTheory(theory);
        printf("Theory %d: %s\n\n", i + 1, theory);
    }

    printf("Thank you for using the Random Conspiracy Theory Generator!\n");
    return 0;
}