//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_ELEMENTS 5

// Function to get a random conspiracy theory
void generateConspiracyTheory(char *theories[MAX_THEORIES], char *subjects[MAX_ELEMENTS], char *actions[MAX_ELEMENTS], char *entities[MAX_ELEMENTS]) {
    int theoryIndex = rand() % MAX_THEORIES;
    int subjectIndex = rand() % MAX_ELEMENTS;
    int actionIndex = rand() % MAX_ELEMENTS;
    int entityIndex = rand() % MAX_ELEMENTS;

    printf("Conspiracy Theory: %s %s %s the %s!\n",
           subjects[subjectIndex],
           actions[actionIndex],
           theories[theoryIndex],
           entities[entityIndex]);
}

int main() {
    srand(time(0));  // Initialize random number generator

    // Arrays to hold parts of the conspiracy theories
    char *theories[MAX_THEORIES] = {
        "the aliens are controlling us",
        "the government is hiding the truth",
        "our pets are spies",
        "the moon landing was faked",
        "the lizard people run Hollywood",
        "the internet is a simulation",
        "time travel is possible but hidden",
        "celebrities are clones",
        "the earth is flat",
        "the pyramids are power plants"
    };

    char *subjects[MAX_ELEMENTS] = {
        "Birds",
        "Television",
        "The Weather",
        "Bigfoot",
        "The Moon"
    };

    char *actions[MAX_ELEMENTS] = {
        "are watching",
        "control",
        "influence",
        "are linked with",
        "manipulate"
    };

    char *entities[MAX_ELEMENTS] = {
        "government officials",
        "scientists",
        "the elite",
        "shadow organizations",
        "the media"
    };

    // Generate a random conspiracy theory
    generateConspiracyTheory(theories, subjects, actions, entities);

    return 0;
}