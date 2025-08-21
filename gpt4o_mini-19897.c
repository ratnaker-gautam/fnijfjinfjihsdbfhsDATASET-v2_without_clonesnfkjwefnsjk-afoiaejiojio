//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_FACTORS 10
#define MAX_LENGTH 256

// Arrays to hold the components of our theories.
const char *agents[] = {
    "aliens",
    "lizard people",
    "secret societies",
    "the government",
    "time travelers",
    "corporate giants",
    "big tech",
    "the Illuminati",
    "invisible forces",
    "ancient aliens"
};

const char *locations[] = {
    "the Bermuda Triangle",
    "Area 51",
    "the moon",
    "the depths of the ocean",
    "the pyramids of Egypt",
    "the Arctic base",
    "underground bunkers",
    "Mars",
    "the Amazon rainforest",
    "the Great Wall of China"
};

const char *events[] = {
    "the moon landing",
    "the assassination of JFK",
    "the fall of the Berlin Wall",
    "the 9/11 attacks",
    "the Roswell incident",
    "the retirement of the Space Shuttle",
    "the vaccine rollout",
    "the Great Depression",
    "the stock market crash of 1929",
    "the rise of social media"
};

const char *effects[] = {
    "to control humanity",
    "to harvest brainwaves",
    "to divert from the real issues",
    "to manipulate time",
    "to keep us from the truth",
    "to prepare us for invasion",
    "to monitor our thoughts",
    "to create a new world order",
    "to access parallel universes",
    "to utilize mind control"
};

// Function to generate a random number within a specified range.
int random_index(int size) {
    return rand() % size;
}

// Function to create a unique conspiracy theory.
void generate_theory(char *buffer) {
    sprintf(buffer, "Theory: %s are using %s to cover up %s %s! What they really want is %s!",
            agents[random_index(sizeof(agents) / sizeof(agents[0]))],
            locations[random_index(sizeof(locations) / sizeof(locations[0]))],
            events[random_index(sizeof(events) / sizeof(events[0]))],
            random_index(2) ? "everywhere" : "right now",
            effects[random_index(sizeof(effects) / sizeof(effects[0]))]);
}

int main() {
    srand(time(NULL)); // Seed the random number generator!
    
    // Buffer to hold the generated conspiracy theory
    char theory[MAX_LENGTH];

    // Enthusiastically print out a series of conspiracy theories!
    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Get ready for a wild ride!\n\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_theory(theory);
        printf("Conspiracy Theory %d: %s\n\n", i + 1, theory);
    }

    printf("Wow! What a trip down the rabbit hole! Remember, not everything is as it seems!\n");
    printf("Generate more theories by rerunning the program! Stay curious!\n");

    return 0;
}