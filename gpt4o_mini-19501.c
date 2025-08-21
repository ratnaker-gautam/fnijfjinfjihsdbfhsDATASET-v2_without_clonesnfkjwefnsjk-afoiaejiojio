//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_THEORIES 5
#define MAX_LINE_LENGTH 256

// Structure to hold conspiracy theory components
typedef struct {
    char *subject;
    char *action;
    char *agent;
    char *outcome;
} ConspiracyTheory;

// Array of possible subjects, actions, agents, and outcomes
const char *subjects[] = {
    "aliens",
    "government",
    "media",
    "big pharma",
    "tech giants"
};

const char *actions[] = {
    "are controlling",
    "are hiding",
    "are using",
    "manipulated",
    "disguised as"
};

const char *agents[] = {
    "the populace",
    "the economy",
    "the weather",
    "our minds",
    "the internet"
};

const char *outcomes[] = {
    "to take over the world.",
    "to distract us from reality.",
    "to keep us submissive.",
    "to gain unlimited power.",
    "to enforce a new world order."
};

// Function to generate a conspiracy theory
void *generate_theory(void *arg) {
    // Seed for random number generation
    srand(time(NULL) + pthread_self());
    
    // Generate a random conspiracy theory
    ConspiracyTheory theory;
    theory.subject = (char *)subjects[rand() % (sizeof(subjects) / sizeof(subjects[0]))];
    theory.action = (char *)actions[rand() % (sizeof(actions) / sizeof(actions[0]))];
    theory.agent = (char *)agents[rand() % (sizeof(agents) / sizeof(agents[0]))];
    theory.outcome = (char *)outcomes[rand() % (sizeof(outcomes) / sizeof(outcomes[0]))];

    // Print the generated conspiracy theory
    printf("Conspiracy Theory:\n");
    printf("%s %s %s %s\n\n", theory.subject, theory.action, theory.agent, theory.outcome);
    
    return NULL;
}

int main() {
    pthread_t threads[MAX_THEORIES];
    
    printf("Generating Conspiracy Theories...\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        pthread_create(&threads[i], NULL, generate_theory, NULL);
    }

    // Join threads to ensure all theories are generated
    for (int i = 0; i < MAX_THEORIES; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Finished generating conspiracy theories.\n");
    return 0;
}