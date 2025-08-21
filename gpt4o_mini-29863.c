//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 50
#define MAX_CHAR 255

// Arrays for conspiracy theory components
const char *subjects[] = {
    "aliens", "big pharma", "the government", "the Illuminati", "the moon landing", 
    "global warming", "woke culture", "5G technology", "the media", "time travelers"
};

const char *actions[] = {
    "are controlling", "created", "monitor", "hide", "manipulate", 
    "experiment on", "infiltrate", "brainwash", "distract", "influence"
};

const char *effects[] = {
    "the mind of the populace", "scientific discoveries", "our thoughts", "the weather", 
    "the economy", "natural disasters", "global politics", "space exploration", 
    "ancient civilizations", "human evolution"
};

const char *locations[] = {
    "in Area 51", "in the Bermuda Triangle", "deep under the sea", "within the Vatican", 
    "on Mars", "in underground bunkers", "in plain sight", "at the center of the Earth", 
    "on the dark side of the moon", "in a secret lab"
};

// Function to generate a conspiracy theory
void generateTheory(char *theory) {
    int subIndex = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int actIndex = rand() % (sizeof(actions) / sizeof(actions[0]));
    int effIndex = rand() % (sizeof(effects) / sizeof(effects[0]));
    int locIndex = rand() % (sizeof(locations) / sizeof(locations[0]));

    // Combine elements to form a theory
    snprintf(theory, MAX_CHAR, "%s %s %s %s %s.", 
             subjects[subIndex], actions[actIndex], effects[effIndex], 
             locations[locIndex], "to control humanity");
}

int main() {
    srand(time(0)); // Seed the random number generator
    char theories[MAX_THEORIES][MAX_CHAR]; // Array to hold multiple theories

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating %d unique conspiracy theories:\n", MAX_THEORIES);
    
    // Generate and display unique conspiracy theories
    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory(theories[i]);
        printf("%d: %s\n", i + 1, theories[i]);
    }
    
    printf("\nRemember: Stay skeptical and question everything!\n");
    return 0;
}