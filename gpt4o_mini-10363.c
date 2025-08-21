//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_THEORIES 5
#define NUM_AGENTS 5
#define NUM_OBJECTS 5
#define NUM_LOCATIONS 5
#define MAX_OUTPUT_LENGTH 256

const char *theories[NUM_THEORIES] = {
    "The moon landing was staged.",
    "Aliens are among us, disguised as common citizens.",
    "The government is controlling the weather.",
    "The secret to immortality is hidden in plain sight.",
    "The internet is a tool for mass surveillance."
};

const char *agents[NUM_AGENTS] = {
    "the Illuminati",
    "lizard people",
    "time travelers",
    "Big Pharma",
    "Secret Society of Coffee Drinkers"
};

const char *objects[NUM_OBJECTS] = {
    "ancient manuscripts",
    "a mysterious artifact",
    "time machines",
    "a quantum computer",
    "mind control devices"
};

const char *locations[NUM_LOCATIONS] = {
    "Area 51",
    "the Bermuda Triangle",
    "a remote island",
    "the depths of the ocean",
    "a hidden underground base"
};

void generateTheory(char *output) {
    // Generate random indices
    int theoryIndex = rand() % NUM_THEORIES;
    int agentIndex = rand() % NUM_AGENTS;
    int objectIndex = rand() % NUM_OBJECTS;
    int locationIndex = rand() % NUM_LOCATIONS;

    // Formulate the conspiracy theory
    snprintf(output, MAX_OUTPUT_LENGTH,
        "Conspiracy Theory: %s claims that %s are using %s at %s to control our minds.\n",
        theories[theoryIndex],
        agents[agentIndex],
        objects[objectIndex],
        locations[locationIndex]
    );
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate multiple conspiracy theories
    char output[MAX_OUTPUT_LENGTH];

    printf("Welcome to the C Random Conspiracy Theory Generator!\n");
    printf("Press Enter to generate a new theory or type 'exit' to quit.\n");

    while (1) {
        // Check for user input
        char input[10];
        fgets(input, sizeof(input), stdin);
        if (strncmp(input, "exit", 4) == 0)
            break;

        // Generate a random conspiracy theory
        generateTheory(output);
        printf("%s", output);
    }

    printf("Thank you for using the C Random Conspiracy Theory Generator!\n");
    return 0;
}