//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// List of possible conspiracy theories
const char *conspiracyTheories[] = {
    "The government is secretly controlled by aliens.",
    "The moon landing was a hoax.",
    "9/11 was an inside job.",
    "The Earth is flat.",
    "The Illuminati is a real organization that controls the world.",
    "Vaccines are dangerous and cause autism.",
    "The CIA killed JFK.",
    "Aliens are visiting Earth and abducting people.",
    "The world is going to end in 2012.",
    "The Holocaust never happened."
};

// List of possible suspects
const char *suspects[] = {
    "The government",
    "The Illuminati",
    "The CIA",
    "Aliens",
    "The Bilderberg Group",
    "The Rothschilds",
    "The Freemasons",
    "The Trilateral Commission",
    "The Council on Foreign Relations",
    "The World Economic Forum"
};

// List of possible motives
const char *motives[] = {
    "To control the world",
    "To make money",
    "To gain power",
    "To protect their secrets",
    "To experiment on humans",
    "To enslave humanity",
    "To destroy the world",
    "To bring about a new world order",
    "To create a global government",
    "To spread their religion"
};

// Generate a random conspiracy theory
void generateConspiracyTheory() {
    // Get a random conspiracy theory
    int conspiracyTheoryIndex = rand() % (sizeof(conspiracyTheories) / sizeof(conspiracyTheories[0]));
    const char *conspiracyTheory = conspiracyTheories[conspiracyTheoryIndex];

    // Get a random suspect
    int suspectIndex = rand() % (sizeof(suspects) / sizeof(suspects[0]));
    const char *suspect = suspects[suspectIndex];

    // Get a random motive
    int motiveIndex = rand() % (sizeof(motives) / sizeof(motives[0]));
    const char *motive = motives[motiveIndex];

    // Print the conspiracy theory
    printf("Conspiracy theory: %s\n", conspiracyTheory);
    printf("Suspect: %s\n", suspect);
    printf("Motive: %s\n", motive);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random conspiracy theory
    generateConspiracyTheory();

    return 0;
}