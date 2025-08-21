//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

const char *events[] = {
    "the moon landing",
    "global warming",
    "aliens visiting Earth",
    "5G technology",
    "vaccines causing autism",
    "the assassination of JFK",
    "Bigfoot sightings",
    "the pyramid construction",
    "the Bermuda Triangle",
    "cryptocurrency manipulation"
};

const char *characters[] = {
    "an anonymous whistleblower",
    "a retired military general",
    "a famous celebrity",
    "a politician with a hidden agenda",
    "an eccentric billionaire",
    "a scientist with secret research",
    "a conspiracy theorist",
    "an internet hacker",
    "a ghost from the past",
    "a time traveler from the future"
};

const char *actions[] = {
    "is covering up",
    "claims to have evidence of",
    "warns about the truth behind",
    "acts suspiciously regarding",
    "is connected to a secret organization about",
    "has released classified documents containing",
    "is manipulating public opinion about",
    "is warned by a source regarding",
    "is in cahoots with",
    "is sabotaging research into"
};

const char *locations[] = {
    "in Area 51",
    "deep in the Amazon rainforest",
    "beneath the surface of the ocean",
    "in the White House basement",
    "within CERN's Large Hadron Collider",
    "in a hidden base on Mars",
    "behind the scenes of Hollywood",
    "within the depths of the Vatican",
    "in the ruins of Atlantis",
    "underneath the Denver International Airport"
};

const char *conclusions[] = {
    "which changes everything we thought we knew.",
    "that could alter humanity's future.",
    "that proves we are not alone.",
    "that may explain why certain events happen.",
    "which could unravel our society.",
    "that illuminates an ancient secret.",
    "which ties back to a long-forgotten civilization.",
    "that suggests something far more sinister is at play.",
    "which raises questions about our reality.",
    "leading us into a new era of enlightenment."
};

void generateTheory(char *result) {
    // Seed the random number generator
    srand(time(0));

    // Pick random elements from the defined arrays
    const char *event = events[rand() % (sizeof(events) / sizeof(events[0]))];
    const char *character = characters[rand() % (sizeof(characters) / sizeof(characters[0]))];
    const char *action = actions[rand() % (sizeof(actions) / sizeof(actions[0]))];
    const char *location = locations[rand() % (sizeof(locations) / sizeof(locations[0]))];
    const char *conclusion = conclusions[rand() % (sizeof(conclusions) / sizeof(conclusions[0]))];

    // Construct the conspiracy theory
    snprintf(result, MAX_LENGTH, "%s alleges that %s %s %s %s", character, event, action, location, conclusion);
}

int main() {
    char theory[MAX_LENGTH];
    printf("Welcome to the Random Conspiracy Theory Generator!\n\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory(theory);
        printf("Theory %d: %s\n", i + 1, theory);
    }

    return 0;
}