//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_ELEMENTS 5

// Arrays of conspiracy theory components
const char *subjects[] = {
    "the government",
    "aliens",
    "big corporations",
    "secret societies",
    "ancient civilizations",
    "time travelers",
    "social media influencers",
    "the Illuminati",
    "scientists",
    "global warming activists"
};

const char *actions[] = {
    "are trying to control",
    "created the pandemic to",
    "are hiding the truth about",
    "manipulated the stock market to",
    "invented fake news to",
    "are monitoring our thoughts through",
    "are behind the rise of",
    "conspire to destroy",
    "suppress information about",
    "have infiltrated"
};

const char *objects[] = {
    "the population",
    "our minds",
    "the economy",
    "our health",
    "our freedom",
    "the weather",
    "the internet",
    "the media",
    "time and space",
    "human evolution"
};

const char *locations[] = {
    "in Area 51",
    "in the Bermuda Triangle",
    "underneath the pyramids",
    "in the remote forests of Alaska",
    "in underground bunkers",
    "at the South Pole",
    "inside our smartphones",
    "in the depths of the ocean",
    "in hidden government bases",
    "in outer space"
};

const char *conclusions[] = {
    "to initiate a new world order.",
    "to become the world's ruling elite.",
    "to eliminate half of humanity.",
    "to distract us from the true power struggles.",
    "while the truth remains hidden for centuries.",
    "that will lead to our doom.",
    "while we remain oblivious.",
    "to keep us in a state of fear and control.",
    "as part of their grand plan.",
    "while they profit off our ignorance."
};

// Function to generate a random conspiracy theory
void generateTheory() {
    int subjectIndex = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int actionIndex = rand() % (sizeof(actions) / sizeof(actions[0]));
    int objectIndex = rand() % (sizeof(objects) / sizeof(objects[0]));
    int locationIndex = rand() % (sizeof(locations) / sizeof(locations[0]));
    int conclusionIndex = rand() % (sizeof(conclusions) / sizeof(conclusions[0]));

    // Print the generated theory
    printf("Theory: %s %s %s %s %s\n",
           subjects[subjectIndex],
           actions[actionIndex],
           objects[objectIndex],
           locations[locationIndex],
           conclusions[conclusionIndex]);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Generating random conspiracy theories...\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory();
    }

    printf("Enjoy your conspiracy theories! Remember to question everything!\n");
    return 0;
}