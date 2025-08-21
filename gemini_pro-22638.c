//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the types of conspiracies
enum conspiracy_type {
    ALIENS,
    BIGFOOT,
    CHEMTRAILS,
    FLAT_EARTH,
    ILLUMINATI,
    JFK,
    LOCKNESS,
    MOON_LANDING,
    NEW_WORLD_ORDER,
    ROSWELL,
    UFOs
};

// Define the list of conspiracy theories
char *conspiracy_theories[] = {
    "Aliens are real and have visited Earth",
    "Bigfoot is a real creature that lives in the forests",
    "Chemtrails are a government plot to spread chemicals over the population",
    "The Earth is flat, not round",
    "The Illuminati is a secret society that controls the world",
    "JFK was assassinated by a conspiracy",
    "The Loch Ness Monster is a real creature that lives in the Loch Ness",
    "The Moon landing was faked",
    "The New World Order is a plan to create a one-world government",
    "The Roswell UFO incident was a government cover-up",
    "UFOs are real and visit Earth regularly"
};

// Define the list of evidence
char *evidence[] = {
    "Crop circles",
    "Grainy photos",
    "Eyewitness accounts",
    "Missing persons",
    "Government documents",
    "Unexplained phenomena",
    "Secret meetings",
    "Coded messages",
    "Conspiracy theories",
    "Alternate realities",
    "Quantum entanglement"
};

// Print a random conspiracy theory
void print_conspiracy_theory() {
    // Get a random conspiracy type
    enum conspiracy_type type = rand() % 11;

    // Get a random conspiracy theory
    char *theory = conspiracy_theories[type];

    // Get a random piece of evidence
    char *ev = evidence[rand() % 11];

    // Print the conspiracy theory
    printf("Conspiracy Theory: %s\n", theory);
    printf("Evidence: %s\n", ev);
    printf("\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Print 10 random conspiracy theories
    for (int i = 0; i < 10; i++) {
        print_conspiracy_theory();
    }

    return 0;
}