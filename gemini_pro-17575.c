//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: satisfied
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the conspiracy theory categories
#define CAT_POLITICS 0
#define CAT_HISTORY 1
#define CAT_SCIENCE 2
#define CAT_CELEBRITY 3
#define CAT_OTHER 4

// Define the conspiracy theories
char *conspiracy_theories[5][10] = {
    {"JFK assassination was a CIA plot",
     "9/11 was an inside job",
     "The moon landing was faked",
     "Climate change is a hoax",
     "The Illuminati controls the world"},
    {"The pyramids were built by aliens",
     "The Loch Ness Monster is real",
     "The Bermuda Triangle is a portal to another dimension",
     "Bigfoot is a hoax",
     "The Roswell UFO crash was a cover-up"},
    {"GMOs are harmful",
     "Vaccines cause autism",
     "The Earth is flat",
     "The sun is a hologram",
     "Time travel is possible"},
    {"Elvis Presley is still alive",
     "Paul McCartney died in 1966",
     "The Beatles were CIA agents",
     "Michael Jackson faked his death",
     "Lady Gaga is a clone"},
    {"Chemtrails are a government mind control experiment",
     "The Denver Airport is a secret underground base",
     "The Area 51 raid was a hoax",
     "The world is going to end in 2012",
     "The government is hiding the truth about aliens"}
};

// Define the conspiracy theory sources
char *conspiracy_theory_sources[5] = {
    "Infowars",
    "The Alex Jones Show",
    "Natural News",
    "The Daily Mail",
    "YouTube"
};

// Generate a random conspiracy theory
void generate_conspiracy_theory() {
    // Get a random category
    int category = rand() % CAT_OTHER;

    // Get a random theory from the category
    int theory = rand() % 10;

    // Get a random source for the theory
    int source = rand() % 5;

    // Print the conspiracy theory
    printf("**BREAKING: ** %s.\n", conspiracy_theories[category][theory]);
    printf("Source: %s\n", conspiracy_theory_sources[source]);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random conspiracy theory
    generate_conspiracy_theory();

    return 0;
}