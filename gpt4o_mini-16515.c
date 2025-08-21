//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 100

const char *categories[] = {
    "government cover-up",
    "extraterrestrial involvement",
    "secret society machinations",
    "biological experiments",
    "time travel technology"
};

const char *characters[] = {
    "the President",
    "aliens from Zeta Reticuli",
    "a shadowy organization known as The Illuminati",
    "a rogue scientist",
    "a retired astronaut"
};

const char *locations[] = {
    "Area 51",
    "the Bermuda Triangle",
    "the Denver International Airport",
    "a remote island in the Pacific",
    "the dark side of the Moon"
};

const char *events[] = {
    "the moon landing",
    "the assassination of JFK",
    "the fall of the Berlin Wall",
    "the discovery of CRISPR technology",
    "the onset of the COVID-19 pandemic"
};

const char *consequences[] = {
    "to control the population",
    "to harvest human organs",
    "to manipulate world markets",
    "to gain eternal youth",
    "to summon interdimensional beings"
};

void generateTheory(char *output) {
    int categoryIndex = rand() % (sizeof(categories) / sizeof(categories[0]));
    int characterIndex = rand() % (sizeof(characters) / sizeof(characters[0]));
    int locationIndex = rand() % (sizeof(locations) / sizeof(locations[0]));
    int eventIndex = rand() % (sizeof(events) / sizeof(events[0]));
    int consequenceIndex = rand() % (sizeof(consequences) / sizeof(consequences[0]));

    sprintf(output, "Theory: %s involves %s at %s regarding %s. The goal is %s.", 
            categories[categoryIndex], 
            characters[characterIndex], 
            locations[locationIndex], 
            events[eventIndex], 
            consequences[consequenceIndex]);
}

int main() {
    srand(time(NULL));
    char theory[256];

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating a random conspiracy theory...\n");

    for (int i = 0; i < MAX_THEORIES; ++i) {
        generateTheory(theory);
        printf("Theory #%d: %s\n\n", i + 1, theory);
    }

    return 0;
}