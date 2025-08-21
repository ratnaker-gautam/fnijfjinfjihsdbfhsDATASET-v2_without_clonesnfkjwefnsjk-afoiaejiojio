//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_LENGTH 256

// Function Prototypes
void generateConspiracy(char *output);
void pickRandomSource(char *source);
void pickRandomTheory(char *theory);
void buildConspiracyTheory(char *output, char *source, char *theory);

const char *sources[] = {
    "ancient texts",
    "government documents",
    "social media",
    "scientific journals",
    "obscure YouTube channels",
    "artistic expressions",
    "distant galaxies",
    "historical archives",
    "the Internet of Things",
    "genealogical research"
};

const char *theories[] = {
    "aliens are manipulating human emotions",
    "the moon landing was staged by time travelers",
    "there's a secret society of cats controlling politicians",
    "the Earth's core is made of cheese",
    "reptilians are altering our DNA",
    "we are living in a simulation created by sentient machines",
    "flat earthers are actually time travelers from a different dimension",
    "the real reason bees are disappearing is to hide advanced tech",
    "weather patterns are controlled by elite coffee drinkers",
    "global warming is a cover-up for cultist weather rituals"
};

int main() {
    srand(time(NULL)); // Seed random number generator

    char conspiracyTheory[MAX_LENGTH];

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generateConspiracy(conspiracyTheory);
        printf("%d. %s\n", i + 1, conspiracyTheory);
    }

    return 0;
}

void generateConspiracy(char *output) {
    char source[MAX_LENGTH];
    char theory[MAX_LENGTH];

    pickRandomSource(source);
    pickRandomTheory(theory);
    buildConspiracyTheory(output, source, theory);
}

void pickRandomSource(char *source) {
    int index = rand() % (sizeof(sources) / sizeof(sources[0]));
    strncpy(source, sources[index], MAX_LENGTH);
}

void pickRandomTheory(char *theory) {
    int index = rand() % (sizeof(theories) / sizeof(theories[0]));
    strncpy(theory, theories[index], MAX_LENGTH);
}

void buildConspiracyTheory(char *output, char *source, char *theory) {
    snprintf(output, MAX_LENGTH, "According to %s, %s.", source, theory);
}