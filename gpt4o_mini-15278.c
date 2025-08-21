//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_PARTS 6
#define MAX_LENGTH 100

// Structures to hold parts of conspiracy theories
const char *subjects[MAX_THEORIES] = {
    "the moon landing",
    "climate change",
    "the government",
    "aliens",
    "Big Pharma",
    "the Illuminati",
    "5G technology",
    "the media",
    "time travel",
    "AI overlords"
};

const char *actions[MAX_PARTS] = {
    "is hiding",
    "wants to control",
    "is manipulating",
    "has secret ties to",
    "has been influencing",
    "is using"
};

const char *causes[MAX_PARTS] = {
    "to maintain power.",
    "to distract us from the truth.",
    "to harvest our energy.",
    "to keep us in fear.",
    "to profit from our ignorance.",
    "to ensure world domination."
};

const char *objects[MAX_PARTS] = {
    "the elites.",
    "extraterrestrial beings.",
    "our thoughts.",
    "the natural world.",
    "technology.",
    "the economy."
};

void generateTheory() {
    int subjectIndex = rand() % MAX_THEORIES;
    int actionIndex = rand() % MAX_PARTS;
    int causeIndexA = rand() % MAX_PARTS;
    int causeIndexB = rand() % MAX_PARTS;

    while (causeIndexA == causeIndexB) {
        causeIndexB = rand() % MAX_PARTS;
    }

    printf("Conspiracy Theory:\n");
    printf("Did you know that %s %s %s %s %s?\n",
           subjects[subjectIndex],
           actions[actionIndex],
           objects[causeIndexA],
           causes[causeIndexA],
           causes[causeIndexB]);
    printf("Join the movement to discover the truth!\n\n");
}

void printInstructions() {
    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Press Enter to generate a new conspiracy theory...\n");
    printf("Type 'exit' to quit the program.\n");
}

void randomSeed() {
    srand(time(NULL));
}

int main() {
    char input[MAX_LENGTH];

    randomSeed();
    printInstructions();

    while (1) {
        fgets(input, sizeof(input), stdin);
        if (strncmp(input, "exit", 4) == 0) {
            break;
        }

        generateTheory();
    }

    printf("Thank you for using the Conspiracy Theory Generator. Stay curious!\n");
    return 0;
}