//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONSPIRACIES 20
#define MAX_PUNCHLINES 10
#define BUFFER_SIZE 256

// Structure to hold conspiracy theory components
typedef struct {
    char *subject;
    char *action;
    char *location;
    char *punchline;
} ConspiracyTheory;

// Function to initialize the conspiracy theories
void initConspiracyTheories(ConspiracyTheory theories[MAX_CONSPIRACIES]) {
    theories[0] = (ConspiracyTheory){"aliens", "control", "Washington D.C.", "They drink coffee to blend in!"};
    theories[1] = (ConspiracyTheory){"lizard people", "manipulate", "Hollywood", "They can't resist performing!"};
    theories[2] = (ConspiracyTheory){"Bigfoot", "watches", "Mountains", "He's just waiting for the right moment to reveal himself!"};
    theories[3] = (ConspiracyTheory){"robots", "take over", "Silicon Valley", "They're secretly coding humanity out!"};
    theories[4] = (ConspiracyTheory){"time travelers", "alter", "World War II", "They just wanted the best WWII memes!"};
    theories[5] = (ConspiracyTheory){"secret societies", "control", "global politics", "Their meetings are just tea parties!"};
    theories[6] = (ConspiracyTheory){"the moon", "isn't real", "space", "It's just a giant satellite for tracking us!"};
    theories[7] = (ConspiracyTheory){"scientists", "hide", "the truth", "because they fear cats ruling the world!"};
    theories[8] = (ConspiracyTheory){"the internet", "is a front", "for giant hamsters", "They're the real overlords!"};
    theories[9] = (ConspiracyTheory){"celebrities", "are clones", "in a hidden lab", "to keep us entertained forever!"};
    theories[10] = (ConspiracyTheory){"the government", "is run by", "squirrels", "And they communicate through nut signals!"};
    theories[11] = (ConspiracyTheory){"music industry", "hides", "truths", "because every song is a spell!"};
    theories[12] = (ConspiracyTheory){"social media", "is controlled by", "hamsters", "who love drama more than humans!"};
    theories[13] = (ConspiracyTheory){"giraffes", "are spies", "in the African savannah", "Their necks help them see everything!"};
    theories[14] = (ConspiracyTheory){"climate change", "is made up", "by the ice cream industry", "to get us to buy more ice cream!"};
    theories[15] = (ConspiracyTheory){"pigeons", "are drones", "sent by spies", "because they’re always watching!"};
    theories[16] = (ConspiracyTheory){"weather forecasts", "are altered by", "fishing communities", "to control the stock market!"};
    theories[17] = (ConspiracyTheory){"zombies", "are actually", "undead workers", "for the real estate market!"};
    theories[18] = (ConspiracyTheory){"Frankenstein", "was a true story", "kept secret", "because he made the best sandwiches!"};
    theories[19] = (ConspiracyTheory){"books", "are portals", "to other dimensions", "That’s why they’re so hard to put down!"};
}

// Function to display a conspiracy theory
void displayConspiracyTheory(ConspiracyTheory theory) {
    printf("Conspiracy Theory:\n");
    printf("  Subject: %s\n", theory.subject);
    printf("  Action: %s\n", theory.action);
    printf("  Location: %s\n", theory.location);
    printf("  Punchline: %s\n\n", theory.punchline);
}

// Function to generate a random conspiracy theory
ConspiracyTheory generateRandomConspiracy(ConspiracyTheory theories[MAX_CONSPIRACIES]) {
    int index = rand() % MAX_CONSPIRACIES;
    return theories[index];
}

int main() {
    srand(time(NULL)); // Seed random number generator

    ConspiracyTheory theories[MAX_CONSPIRACIES];
    initConspiracyTheories(theories);

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Press Enter to generate a theory, or type 'exit' to quit.\n");
    
    char input[BUFFER_SIZE];
    while (1) {
        fgets(input, BUFFER_SIZE, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break; // Exit loop if the user types 'exit'
        }

        ConspiracyTheory theory = generateRandomConspiracy(theories);
        displayConspiracyTheory(theory);
    }

    printf("Thank you for using the Conspiracy Theory Generator. Stay curious!\n");
    return 0;
}