//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_CHAR_LENGTH 256

// Struct to hold various parts of the theory
typedef struct {
    char subject[MAX_CHAR_LENGTH];
    char location[MAX_CHAR_LENGTH];
    char event[MAX_CHAR_LENGTH];
    char agent[MAX_CHAR_LENGTH];
} TheoryComponents;

// Function prototypes
void generateTheory(TheoryComponents *theory);
void printTheory(TheoryComponents theory);
void initializeComponents(TheoryComponents *theory);
void randomizeArray(char arr[][MAX_CHAR_LENGTH], int size);

const char subjects[MAX_THEORIES][MAX_CHAR_LENGTH] = {
    "the moon landing",
    "the theory of evolution",
    "climate change",
    "major historical events",
    "the internet",
    "the human genome project",
    "global pandemics",
    "ancient civilizations",
    "artificial intelligence",
    "time travel"
};

const char locations[MAX_THEORIES][MAX_CHAR_LENGTH] = {
    "Area 51",
    "the Bermuda Triangle",
    "the Vatican",
    "Wall Street",
    "Silicon Valley",
    "the Great Pyramid of Giza",
    "the Arctic Circle",
    "Los Alamos",
    "the Internet",
    "a secret bunker"
};

const char events[MAX_THEORIES][MAX_CHAR_LENGTH] = {
    "were staged by the government",
    "were manipulated to alter our perception",
    "were foretold by ancient texts",
    "were a distraction for something larger",
    "are not what they seem",
    "involve extraterrestrial life",
    "are dictated by elite powers",
    "are controlled by a vast network",
    "pose an existential threat",
    "unfolded according to a secret plan"
};

const char agents[MAX_THEORIES][MAX_CHAR_LENGTH] = {
    "shadowy figures",
    "the Freemasons",
    "scientists in lab coats",
    "the Illuminati",
    "politicians",
    "corporate executives",
    "powerful tech companies",
    "secret societies",
    "time travelers",
    "aliens"
};

int main() {
    srand(time(NULL)); // Seed for random generator
    TheoryComponents theory;

    // Generate and print multiple conspiracy theories
    for (int i = 0; i < 5; i++) {
        generateTheory(&theory);
        printTheory(theory);
    }

    return 0;
}

// Function to generate a conspiracy theory
void generateTheory(TheoryComponents *theory) {
    // Randomly assign values to the theory components
    strcpy(theory->subject, subjects[rand() % MAX_THEORIES]);
    strcpy(theory->location, locations[rand() % MAX_THEORIES]);
    strcpy(theory->event, events[rand() % MAX_THEORIES]);
    strcpy(theory->agent, agents[rand() % MAX_THEORIES]);
}

// Function to print the generated theory
void printTheory(TheoryComponents theory) {
    printf("Conspiracy Theory:\n");
    printf("Did you know that %s %s? It's believed that %s by %s.\n", 
       theory.subject, 
       theory.event, 
       theory.agent, 
       theory.location);
    printf("---------------------------------------------\n");
}