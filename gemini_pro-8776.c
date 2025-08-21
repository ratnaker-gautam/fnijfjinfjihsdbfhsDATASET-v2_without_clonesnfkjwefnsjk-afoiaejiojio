//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Conspiracy theory titles
char *titles[] = {
    "The Illuminati Control the World",
    "Aliens Built the Pyramids",
    "The Moon Landing Was Faked",
    "JFK Was Assassinated by a Secret Cabal",
    "Elvis Presley Is Still Alive",
    "9/11 Was an Inside Job",
    "The Earth Is Flat",
    "The CIA Created AIDS",
    "Chemtrails Are Real",
    "The New World Order Is Coming"
};

// Conspiracy theory descriptions
char *descriptions[] = {
    "A secret society of elites controls the world's governments and economies.",
    "Extraterrestrials visited Earth thousands of years ago and helped to build the pyramids.",
    "The Apollo 11 moon landing was a hoax staged by NASA and the United States government.",
    "President John F. Kennedy was assassinated by a conspiracy involving the CIA, the Mafia, and the military-industrial complex.",
    "Elvis Presley did not die in 1977, but instead faked his death and went into hiding.",
    "The September 11, 2001 terrorist attacks were orchestrated by the U.S. government as a pretext for war.",
    "The Earth is not a sphere, but instead a flat disc surrounded by a wall of ice.",
    "The CIA created the AIDS virus as a weapon of biological warfare.",
    "The government is spraying chemicals into the atmosphere to control the population.",
    "A global conspiracy is working to establish a one-world government."
};

// Generate a random conspiracy theory
void generate_conspiracy_theory() {
    // Seed the random number generator
    srand(time(NULL));

    // Get a random title and description
    int title_index = rand() % 10;
    int description_index = rand() % 10;

    // Print the conspiracy theory
    printf("Conspiracy Theory:\n\n");
    printf("Title: %s\n\n", titles[title_index]);
    printf("Description: %s\n\n", descriptions[description_index]);
}

int main() {
    // Generate a random conspiracy theory
    generate_conspiracy_theory();

    return 0;
}