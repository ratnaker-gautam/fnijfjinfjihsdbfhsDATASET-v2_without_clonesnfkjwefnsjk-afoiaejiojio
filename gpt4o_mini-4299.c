//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 256
#define NUM_THEORIES 10
#define NUM_ELEMENTS 5
#define NUM_ADJECTIVES 5
#define MAX_SIZE 20

// Global arrays for conspiracy components
const char *subjects[NUM_THEORIES] = {
    "Aliens",
    "Big Pharma",
    "the Illuminati",
    "Climate Change Activists",
    "The Moon Landing Hoax",
    "Reptilian Overlords",
    "The Government",
    "Robots",
    "Social Media Giants",
    "Time Travelers"
};

const char *actions[NUM_THEORIES] = {
    "are secretly controlling",
    "want to distract us from",
    "created to manipulate",
    "are plotting against",
    "are hiding the truth about",
    "steal our ideas for",
    "want to enslave",
    "suppress information about",
    "are experimenting on",
    "send messages through"
};

const char *goals[NUM_THEORIES] = {
    "our thoughts",
    "the economy",
    "our health",
    "the weather",
    "human evolution",
    "the stock market",
    "global politics",
    "our daily lives",
    "the internet",
    "the population"
};

const char *adjectives[NUM_ADJECTIVES] = {
    "mind-numbing",
    "revolutionary",
    "outlandish",
    "unbelievable",
    "groundbreaking"
};

const char *locations[NUM_THEORIES] = {
    "Area 51",
    "underground laboratories",
    "the depths of the ocean",
    "the White House",
    "the Vatican",
    "Silicon Valley",
    "the Bermuda Triangle",
    "Mars",
    "the Moon",
    "hidden bunkers"
};

// Function to generate a random conspiracy theory
void generate_conspiracy_theory(char *theory) {
    // Seed the random number generator
    srand(time(0));
    
    // Pick random elements for the conspiracy theory
    const char *subject = subjects[rand() % NUM_THEORIES];
    const char *action = actions[rand() % NUM_THEORIES];
    const char *goal = goals[rand() % NUM_THEORIES];
    const char *adjective = adjectives[rand() % NUM_ADJECTIVES];
    const char *location = locations[rand() % NUM_THEORIES];

    // Create the conspiracy theory
    snprintf(theory, MAX_LENGTH, "%s %s %s. It's a %s plot happening in %s.",
             subject, action, goal, adjective, location);
}

int main() {
    char theory[MAX_LENGTH];
    int number_of_theories = 5; // Number of theories to generate

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating %d conspiracy theories...\n\n", number_of_theories);

    for (int i = 0; i < number_of_theories; i++) {
        generate_conspiracy_theory(theory);
        printf("Conspiracy Theory #%d: %s\n", i + 1, theory);
    }

    printf("\nRemember, stay curious and question everything!\n");
    return 0;
}