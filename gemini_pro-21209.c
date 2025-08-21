//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// List of possible conspiracy theories
const char *conspiracy_theories[] = {
    "The Earth is flat.",
    "The moon landing was faked.",
    "Aliens are real and have visited Earth.",
    "The government is secretly controlled by a cabal of reptilian humanoids.",
    "The COVID-19 pandemic was planned by Bill Gates to control the population.",
    "The world is run by a secret society of Illuminati.",
    "The Holocaust never happened.",
    "9/11 was an inside job.",
    "The JFK assassination was a conspiracy.",
    "Princess Diana was murdered by the British royal family.",
    "The CIA is involved in drug trafficking.",
    "The FBI is spying on American citizens.",
    "The Bilderberg Group is a secret cabal of world leaders.",
    "The Trilateral Commission is a secret cabal of world elites.",
    "The Council on Foreign Relations is a secret cabal of American elites."
};

// Generate a random conspiracy theory
char *generate_conspiracy_theory() {
    // Get a random index into the conspiracy theories array
    int index = rand() % (sizeof(conspiracy_theories) / sizeof(char *));

    // Return the conspiracy theory at the random index
    return conspiracy_theories[index];
}

// Print a random conspiracy theory
void print_conspiracy_theory() {
    // Generate a random conspiracy theory
    char *conspiracy_theory = generate_conspiracy_theory();

    // Print the conspiracy theory
    printf("Random conspiracy theory: %s\n", conspiracy_theory);
}

int main() {
    // Set the random seed
    srand(time(NULL));

    // Print a random conspiracy theory 10 times
    for (int i = 0; i < 10; i++) {
        print_conspiracy_theory();
    }

    return 0;
}