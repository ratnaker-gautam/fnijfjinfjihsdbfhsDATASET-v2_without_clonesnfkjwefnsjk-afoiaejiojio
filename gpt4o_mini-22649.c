//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

const char *subjects[] = {
    "The government", 
    "The moon", 
    "Aliens", 
    "Artificial Intelligence", 
    "The old world leaders", 
    "The survivors", 
    "Time travelers", 
    "The new generation", 
    "The last human",
    "The mutants"
};

const char *activities[] = {
    "are secretly", 
    "have been controlling", 
    "have collaborated with", 
    "plan to eliminate", 
    "are hoarding",
    "are building alliances with",
    "have replaced all", 
    "are using the remnants of",
    "are infiltrating",
    "are creating myths about"
};

const char *objects[] = {
    "nuclear weapons", 
    "ancient technology", 
    "food supplies", 
    "the weather", 
    "the remaining animals",
    "the last tree",
    "survival manuals", 
    "cryptic signals", 
    "the ozone layer", 
    "the alternate dimensions"
};

const char *results[] = {
    "to regain control of humanity.", 
    "to resurrect the old world.",
    "to control our minds.", 
    "to pave the way for their return.",
    "to initiate a new era of dominance.", 
    "to manipulate our reality.", 
    "to obliterate the concept of free will.",
    "to provoke a cataclysmic event.",
    "to ensure their survival at any cost.", 
    "to turn us all into their minions."
};

void generateConspiracyTheory(char *theory) {
    int subjectIndex = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int activityIndex = rand() % (sizeof(activities) / sizeof(activities[0]));
    int objectIndex = rand() % (sizeof(objects) / sizeof(objects[0]));
    int resultIndex = rand() % (sizeof(results) / sizeof(results[0]));

    snprintf(theory, MAX_LENGTH, "%s %s %s %s", 
             subjects[subjectIndex], 
             activities[activityIndex], 
             objects[objectIndex], 
             results[resultIndex]);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char theory[MAX_LENGTH];
    
    printf("=== Post-Apocalyptic Conspiracy Theory Generator ===\n\n");
    
    for (int i = 0; i < MAX_THEORIES; i++) {
        generateConspiracyTheory(theory);
        printf("Theory %d: %s\n", i + 1, theory);
    }

    printf("\nRemember, trust no one, not even yourself...\n");

    return 0;
}