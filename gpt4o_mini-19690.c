//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_ELEMENTS 5

const char *agendas[] = {
    "aliens",
    "lizard people",
    "time travelers",
    "the government",
    "scientists",
};

const char *locations[] = {
    "Area 51",
    "the Bermuda Triangle",
    "Walmart's secret basement",
    "your grandma's attic",
    "the moon"
};

const char *motives[] = {
    "to control our minds",
    "to steal our socks",
    "to make us forget our pet hamsters",
    "to distract us from the real problems",
    "to launch a new flavor of potato chips"
};

const char *disguises[] = {
    "in superhero costumes",
    "as your friendly neighborhood pizza delivery guy",
    "wearing clown wigs",
    "dressed as pineapples",
    "in suits made of spaghetti"
};

const char *conclusions[] = {
    "is clearly the work of the Illuminati.",
    "proves that we never really landed on the moon.",
    "means that we're all part of a giant experiment.",
    "indicates that cats are plotting against us.",
    "is simply an elaborate joke played by squirrels."
};

void generateConspiracyTheory(char *output) {
    int agendaIndex = rand() % (sizeof(agendas) / sizeof(agendas[0]));
    int locationIndex = rand() % (sizeof(locations) / sizeof(locations[0]));
    int motiveIndex = rand() % (sizeof(motives) / sizeof(motives[0]));
    int disguiseIndex = rand() % (sizeof(disguises) / sizeof(disguises[0]));
    int conclusionIndex = rand() % (sizeof(conclusions) / sizeof(conclusions[0]));

    sprintf(output, "Have you heard about the theory that %s are secretly doing something at %s %s? They are %s, and this %s",
            agendas[agendaIndex], locations[locationIndex], motives[motiveIndex], disguises[disguiseIndex], conclusions[conclusionIndex]);
}

int main() {
    srand(time(NULL));
    char theory[512];

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Get ready to dive into the most absurd theories of our time...\n");
    
    for (int i = 0; i < MAX_THEORIES; i++) {
        generateConspiracyTheory(theory);
        printf("Theory %d: %s\n", i + 1, theory);
    }
    
    printf("Remember, don't take these theories too seriously... or do!\n");
    printf("Who knows, maybe next time you're at Walmart, keep an eye out for lizard people in disguise!\n");

    return 0;
}