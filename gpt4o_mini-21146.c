//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACIES 10
#define MAX_FACTS 10
#define MAX_THEORIES 10

// Conspiracy theory components
const char *conspiracyShapes[] = {
    "pyramids", "cubes", "hexagons", "spirals", "spheres", "triangles"
};

const char *involvedGroups[] = {
    "aliens", "lizard people", "Illuminati", "time travelers", "big corporations", "government spies"
};

const char *unusualEvents[] = {
    "the Great Wall of China wasn't built by humans", 
    "the moon is a hologram", 
    "birds are government drones", 
    "the pyramids were power plants", 
    "time travel is real but suppressed", 
    "the internet is run by telepathic dogs"
};

const char *solutions[] = {
    "we need to chant every Friday at midnight", 
    "plant a garden of rubber plants", 
    "code a message in Morse on your roof", 
    "wear tinfoil hats at all times", 
    "only drink green tea imported from Antarctica", 
    "use crystals to harness energy from the sun"
};

const char *endOfTheWorldEvents[] = {
    "will align in the next full moon", 
    "are predicted by ancient Mayans", 
    "are kept secret by major governments", 
    "will happen the day when cats rule the internet", 
    "are reflected in the patterns of tree rings", 
    "are awaiting the return of the ancient gods"
};

// Function declarations
void generateConspiracyTheory();
char* randomElement(const char *array[], int size);

// Main program
int main() {
    srand(time(NULL));
    
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("--------------------------------------------------\n\n");
    
    for (int i = 0; i < MAX_THEORIES; i++) {
        generateConspiracyTheory();
        printf("\n");
    }

    return 0;
}

// Function to generate a conspiracy theory
void generateConspiracyTheory() {
    printf("Conspiracy Theory #%d:\n", rand() % 1000);
    
    char *shape = randomElement(conspiracyShapes, sizeof(conspiracyShapes) / sizeof(conspiracyShapes[0]));
    char *group = randomElement(involvedGroups, sizeof(involvedGroups) / sizeof(involvedGroups[0]));
    char *event = randomElement(unusualEvents, sizeof(unusualEvents) / sizeof(unusualEvents[0]));
    char *solution = randomElement(solutions, sizeof(solutions) / sizeof(solutions[0]));
    char *endEvent = randomElement(endOfTheWorldEvents, sizeof(endOfTheWorldEvents) / sizeof(endOfTheWorldEvents[0]));

    printf("Did you know that %s?\n", event);
    printf("It is said that %s are behind this.\n", group);
    printf("To protect ourselves, %s.\n", solution);
    printf("Furthermore, this phenomenon %s.\n", endEvent);
}

// Function to randomly select an element from an array
char* randomElement(const char *array[], int size) {
    return (char *)array[rand() % size];
}