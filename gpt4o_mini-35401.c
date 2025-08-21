//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_THEORIES 10
#define MAX_LENGTH 200

const char *theories[NUM_THEORIES] = {
    "The moon landing was staged by a secret organisation to distract us from the experiments happening in Antarctica.",
    "Cats are actually spies, sent by the government to monitor human behavior.",
    "Birds aren't real; they're surveillance drones created to spy on the public.",
    "The world's major companies are collaborating to hide the existence of a parallel dimension.",
    "Aliens are using Earth as a farm, harvesting human emotions as fuel for their spaceships.",
    "The internet is a tool created by ancient civilizations to control modern society's thoughts.",
    "Time travel has been invented, but the government prevents anyone from returning to prevent paradoxes.",
    "The pyramids were built by extraterrestrial beings as beacons to communicate with their home planet.",
    "Climate change is a ploy to distract us from an incoming asteroid.",
    "Famous historical figures are actually holograms created to guide society’s agenda."
};

const char *characteristics[] = {
    "hidden agendas", "secretive organisations", "government cover-ups", "mind control",
    "alien interference", "ancient technologies", "lost civilizations", "artificial intelligence",
    "occult practices", "parallel universes"
};

void generateTheory(char *buffer) {
    int theory_index = rand() % NUM_THEORIES;
    int char_index = rand() % (sizeof(characteristics) / sizeof(characteristics[0]));
    
    sprintf(buffer, "CONSPIRACY THEORY: %s This is linked to %s.", theories[theory_index], characteristics[char_index]);
}

int main() {
    char conspiracyTheory[MAX_LENGTH];
    int numOfTheories = 5;

    srand(time(NULL)); // Seed randomness based on the current time

    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Generating %d random conspiracy theories:\n\n", numOfTheories);
    
    for (int i = 0; i < numOfTheories; i++) {
        generateTheory(conspiracyTheory);
        printf("%s\n", conspiracyTheory);
    }

    printf("\nNote: The above theories are purely fictional and for entertainment purposes only.\n");
    return 0;
}