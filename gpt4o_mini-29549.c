//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_STATEMENTS 5

// Struct to hold conspiracy theory components
typedef struct {
    char *subjects[MAX_THEORIES];
    char *actions[MAX_THEORIES];
    char *objects[MAX_THEORIES];
    char *locations[MAX_THEORIES];
} TheoryComponents;

// Function to initialize theory components
void initializeTheoryComponents(TheoryComponents *theory) {
    theory->subjects[0] = "Squirrels";
    theory->subjects[1] = "Aliens";
    theory->subjects[2] = "Dinosaurs";
    theory->subjects[3] = "Cats";
    theory->subjects[4] = "Corporate Executives";
    
    theory->actions[0] = "control";
    theory->actions[1] = "monitor";
    theory->actions[2] = "sabotage";
    theory->actions[3] = "predict";
    theory->actions[4] = "influence";
    
    theory->objects[0] = "the weather";
    theory->objects[1] = "your dreams";
    theory->objects[2] = "the Internet";
    theory->objects[3] = "traffic lights";
    theory->objects[4] = "the stock market";
    
    theory->locations[0] = "in the park";
    theory->locations[1] = "under your bed";
    theory->locations[2] = "on the far side of the moon";
    theory->locations[3] = "inside your favorite book";
    theory->locations[4] = "in your neighbor's garage";
}

// Function to generate a random conspiracy theory
void generateConspiracyTheory(TheoryComponents *theory) {
    // Seed random number generator
    srand(time(NULL));

    // Pick random components
    int subjectIndex = rand() % MAX_THEORIES;
    int actionIndex = rand() % MAX_THEORIES;
    int objectIndex = rand() % MAX_THEORIES;
    int locationIndex = rand() % MAX_THEORIES;

    // Create the conspiracy theory
    printf("Cheerful Conspiracy Theory:\n");
    printf("%s %s %s %s!\n", 
           theory->subjects[subjectIndex], 
           theory->actions[actionIndex], 
           theory->objects[objectIndex], 
           theory->locations[locationIndex]);
}

int main() {
    TheoryComponents theory;
    initializeTheoryComponents(&theory);

    // Generate multiple conspiracy theories
    for (int i = 0; i < 5; i++) {
        generateConspiracyTheory(&theory);
        printf("\n");
    }

    return 0;
}