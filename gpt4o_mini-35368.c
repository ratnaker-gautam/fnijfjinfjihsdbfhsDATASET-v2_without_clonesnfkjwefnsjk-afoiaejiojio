//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_ELEMENTS 5

const char *subjects[] = {
    "the moon landing",
    "aliens",
    "Bigfoot",
    "the Loch Ness Monster",
    "the Bermuda Triangle",
    "area 51",
    "climate change",
    "vaccine development",
    "illuminati",
    "Odin's realm"
};

const char *actions[] = {
    "was staged",
    "is being controlled by the government",
    "does not exist",
    "is actually a cover-up for something bigger",
    "is linked to the secret society",
    "was discovered by a famous scientist who mysteriously disappeared",
    "is a distraction from real events",
    "is being used to manipulate the populace",
    "is connected to ancient myths and legends",
    "is a result of time travelers"
};

const char *consequences[] = {
    "to distract us from reality.",
    "to hide the truth from mankind.",
    "to control our thoughts and actions.",
    "to prepare us for an alien invasion.",
    "to maintain the existence of a parallel universe.",
    "to engage in an inter-dimensional war.",
    "to reset the timeline.",
    "to prevent humanity from advancing.",
    "to introduce new world orders.",
    "to confuse us with misinformation."
};

void generateConspiracyTheory(char *theory) {
    srand(time(NULL));
    int subjectIndex = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int actionIndex = rand() % (sizeof(actions) / sizeof(actions[0]));
    int consequenceIndex = rand() % (sizeof(consequences) / sizeof(consequences[0]));

    sprintf(theory, "Did you know that %s %s %s", subjects[subjectIndex], actions[actionIndex], consequences[consequenceIndex]);
}

int main() {
    char theory[256];

    printf("Hold onto your tinfoil hats, folks!\n");
    printf("Here comes today's astonishing conspiracy theory:\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        generateConspiracyTheory(theory);
        printf("%d. %s\n", i + 1, theory);
    }

    printf("\nCan you believe that? The truth is out there!\n");

    return 0;
}