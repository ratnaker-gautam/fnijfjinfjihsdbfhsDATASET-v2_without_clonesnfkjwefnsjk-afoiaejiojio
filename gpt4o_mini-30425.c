//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 256
#define NUM_THEORIES 5
#define NUM_AGENTS 5
#define NUM_LOCATIONS 5
#define NUM_FACTS 5

// Function to generate a random conspiracy theory
void generateConspiracyTheory(char *theory, const char *agents[], const char *locations[], const char *facts[]) {
    int agentIndex = rand() % NUM_AGENTS;
    int locationIndex = rand() % NUM_LOCATIONS;
    int factIndex = rand() % NUM_FACTS;

    sprintf(theory, "The %s are secretly controlling things from %s. %s.", agents[agentIndex], locations[locationIndex], facts[factIndex]);
}

// Function to initialize random seed
void initializeRandom() {
    srand(time(NULL));
}

// Function to display the conspiracy theory
void displayTheory(const char *theory) {
    printf("Generated Conspiracy Theory:\n");
    printf("%s\n", theory);
}

// Function to populate conspiratorial agents
void populateAgents(const char *agents[]) {
    agents[0] = "Illuminati";
    agents[1] = "Aliens";
    agents[2] = "Freemasons";
    agents[3] = "Big Pharma";
    agents[4] = "Reptilian Elite";
}

// Function to populate locations
void populateLocations(const char *locations[]) {
    locations[0] = "the Moon";
    locations[1] = "Area 51";
    locations[2] = "the Bermuda Triangle";
    locations[3] = "the Vatican";
    locations[4] = "Walmart distribution centers";
}

// Function to populate facts
void populateFacts(const char *facts[]) {
    facts[0] = "They are using mind control via social media";
    facts[1] = "They have a device that can manipulate weather";
    facts[2] = "They are communicating with dolphins for intelligence";
    facts[3] = "They are altering the DNA of humans for their own agenda";
    facts[4] = "They have already taken over key political figures";
}

int main() {
    // Seed random number generator
    initializeRandom();

    // Create arrays to store agents, locations, and facts
    const char *agents[NUM_AGENTS];
    const char *locations[NUM_LOCATIONS];
    const char *facts[NUM_FACTS];

    // Populate arrays with data
    populateAgents(agents);
    populateLocations(locations);
    populateFacts(facts);

    // Generate and display conspiracy theories
    for (int i = 0; i < NUM_THEORIES; i++) {
        char theory[MAX_LENGTH];
        generateConspiracyTheory(theory, agents, locations, facts);
        displayTheory(theory);
        printf("\n");
    }

    return 0;
}