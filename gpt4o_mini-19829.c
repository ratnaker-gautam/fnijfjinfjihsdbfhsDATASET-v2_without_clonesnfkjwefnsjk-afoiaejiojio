//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define NUM_THEORIES 10
#define MAX_LENGTH 256

// Structure to hold a conspiracy theory
typedef struct {
    char theory[MAX_LENGTH];
} ConspiracyTheory;

// Function to generate a random conspiracy theory
void* generateTheory(void* arg) {
    ConspiracyTheory* theory = (ConspiracyTheory*)arg;

    const char* subjects[] = {
        "the moon landing",
        "bigfoot",
        "the Illuminati",
        "aliens",
        "the Bermuda Triangle",
        "Chemtrails",
        "9/11",
        "the Flat Earth theory",
        "vaccines",
        "the Loch Ness Monster"
    };

    const char* actions[] = {
        "was staged by NASA",
        "is a government experiment",
        "is being covered up by world leaders",
        "is controlled by a secret society",
        "is a distraction from the real issues",
        "is a hoax made by Hollywood",
        "is an alien breeding program",
        "is actually a portal to another dimension",
        "was created to control the population",
        "is supported by scientific evidence"
    };

    const char* outcomes[] = {
        "to distract us from the truth.",
        "to stop us from realizing our potential.",
        "to keep the masses in check.",
        "to divert attention from corporate greed.",
        "to hide the existence of parallel universes.",
        "to ensure human enslavement.",
        "to make us question our own realities.",
        "to prevent us from taking action.",
        "to maintain power structures.",
        "to cover up the real benefactors."
    };

    // Generate a random conspiracy theory
    srand(time(NULL) ^ pthread_self()); // Seed with a combination of time and thread ID
    int subjIndex = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int actIndex = rand() % (sizeof(actions) / sizeof(actions[0]));
    int outIndex = rand() % (sizeof(outcomes) / sizeof(outcomes[0]));

    snprintf(theory->theory, MAX_LENGTH, "Did you know that %s %s %s", subjects[subjIndex], actions[actIndex], outcomes[outIndex]);
    
    return NULL;
}

// Function to print the generated conspiracy theories
void printTheories(ConspiracyTheory theories[], int numTheories) {
    printf("Generated Conspiracy Theories:\n");
    for (int i = 0; i < numTheories; i++) {
        printf("%d: %s\n", i + 1, theories[i].theory);
    }
}

int main() {
    pthread_t threads[NUM_THEORIES];
    ConspiracyTheory theories[NUM_THEORIES];

    // Generate theories asynchronously
    for (int i = 0; i < NUM_THEORIES; i++) {
        pthread_create(&threads[i], NULL, generateTheory, (void*)&theories[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THEORIES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the generated conspiracy theories
    printTheories(theories, NUM_THEORIES);

    return 0;
}