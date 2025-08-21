//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_ELEMENTS 50
#define MAX_LENGTH 200

typedef struct {
    char *conspiracy;
    char *agents[MAX_ELEMENTS];
    char *locations[MAX_ELEMENTS];
    char *events[MAX_ELEMENTS];
    char *theories[MAX_THEORIES];
} ConspiracyTheory;

const char *conspiracyIdeas[] = {
    "The Moon landing was staged by NASA.",
    "Birds are actually government surveillance drones.",
    "The Earth is flat and the elites are hiding it.",
    "Vaccines are a plot to control the population.",
    "Aliens have been living among us for years.",
    "Ancient civilizations had advanced technology.",
    "The world is run by a secret society of lizard people.",
    "Time travel is possible but is kept secret.",
    "The media is controlled by a single corporation.",
    "The pyramids were built by extraterrestrials."
};

const char *agents[] = {
    "the Illuminati",
    "the Freemasons",
    "the government",
    "NASA",
    "big pharmaceutical companies",
    "Area 51 scientists",
    "lizard people",
    "the CIA",
    "time travelers",
    "the media moguls"
};

const char *locations[] = {
    "in Area 51",
    "under the Denver Airport",
    "in the Bermuda Triangle",
    "inside the Vatican",
    "in Antarctica",
    "on Mars",
    "in your neighbor's backyard",
    "under the sea",
    "in a hidden underground base",
    "in the Moon's dark side"
};

const char *events[] = {
    "the fake alien invasion",
    "the 9/11 attacks",
    "the discovery of Atlantis",
    "the Roswell crash",
    "the assassination of JFK",
    "the advent of social media",
    "the creation of the internet",
    "the 1984 Olympics",
    "the fall of the Berlin Wall",
    "the COVID-19 pandemic"
};

void generateTheory(ConspiracyTheory *ct) {
    int i;
  
    // Choose a random conspiracy idea
    ct->conspiracy = (char *)conspiracyIdeas[rand() % (sizeof(conspiracyIdeas) / sizeof(conspiracyIdeas[0]))];
  
    // Generate random agents
    for (i = 0; i < MAX_ELEMENTS / 2; i++) {
        ct->agents[i] = (char *)agents[rand() % (sizeof(agents) / sizeof(agents[0]))];
    }
  
    // Generate random locations
    for (i = 0; i < MAX_ELEMENTS / 2; i++) {
        ct->locations[i] = (char *)locations[rand() % (sizeof(locations) / sizeof(locations[0]))];
    }

    // Generate random events
    for (i = 0; i < MAX_THEORIES; i++) {
        ct->theories[i] = (char *)events[rand() % (sizeof(events) / sizeof(events[0]))];
    }    
}

void printTheory(const ConspiracyTheory *ct) {
    printf("Conspiracy Theory: %s\n", ct->conspiracy);
    printf("Agents involved: ");
    for (int i = 0; i < MAX_ELEMENTS / 2; i++) {
        printf("%s, ", ct->agents[i]);
    }
    printf("\nLocations: ");
    for (int i = 0; i < MAX_ELEMENTS / 2; i++) {
        printf("%s, ", ct->locations[i]);
    }
    printf("\nRelated Events: ");
    for (int i = 0; i < MAX_THEORIES; i++) {
        printf("%s, ", ct->theories[i]);
    }
    printf("\n\n");
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    ConspiracyTheory ct[MAX_THEORIES];
  
    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory(&ct[i]);
        printTheory(&ct[i]);
    }  
    
    return 0; 
}