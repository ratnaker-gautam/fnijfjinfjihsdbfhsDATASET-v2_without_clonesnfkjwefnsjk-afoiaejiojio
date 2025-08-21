//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

// Define structures for conspiracy theories
typedef struct {
    char *topic;
    char *claim;
    char *evidence;
} ConspiracyTheory;

// Function to generate a random conspiracy theory
void generateTheory(ConspiracyTheory *theories, int index) {
    char *topics[] = {
        "aliens", "the moon landing", "Bigfoot", "the Illuminati",
        "vaccines", "time travel", "area 51", "lizard people",
        "mind control", "5G technology"
    };
    
    char *claims[] = {
        "are taking over the world.",
        "never actually happened, it's all fake.",
        "are being hidden by the government.",
        "control the media to manipulate public opinion.",
        "make you sick to control the population.",
        "is a government experiment on human minds.",
        "are storing items recovered from crashed UFOs.",
        "are disguised as world leaders.",
        "are used to implant thoughts in our heads.",
        "cause health issues to distract from real problems."
    };
    
    char *evidences[] = {
        "I've seen the files!",
        "There's a video online that proves it.",
        "Experts can't explain this phenomenon.",
        "Just look at the statistics!",
        "You can't trust mainstream media.",
        "The truth is out there!",
        "It's a cover-up, plain and simple.",
        "Witnesses have come forward!",
        "There were too many coincidences.",
        "They've been caught in lies before!"
    };

    // Randomly select elements
    int topicIdx = rand() % (sizeof(topics) / sizeof(topics[0]));
    int claimIdx = rand() % (sizeof(claims) / sizeof(claims[0]));
    int evidenceIdx = rand() % (sizeof(evidences) / sizeof(evidences[0]));

    theories[index].topic = topics[topicIdx];
    theories[index].claim = claims[claimIdx];
    theories[index].evidence = evidences[evidenceIdx];

    // Base case: if we have generated enough theories
    if (index < MAX_LINES - 1) {
        // Recursive call to generate next theory
        generateTheory(theories, index + 1);
    }
}

// Function to print the conspiracy theories
void printTheories(ConspiracyTheory *theories, int index) {
    if (index < MAX_LINES) {
        printf("Theory %d: %s %s %s\n", index + 1, theories[index].topic, theories[index].claim, theories[index].evidence);
        // Recursive call to print the next theory
        printTheories(theories, index + 1);
    }
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    // Create an array of conspiracy theories
    ConspiracyTheory theories[MAX_LINES];

    // Generate conspiracy theories
    generateTheory(theories, 0);

    // Print the generated conspiracy theories
    printTheories(theories, 0);

    return 0;
}