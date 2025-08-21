//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

const char *subjects[] = {
    "aliens",
    "government",
    "lizards",
    "big tech",
    "hollywood",
    "climate change",
    "vaccines",
    "time travelers",
    "secret societies",
    "cults"
};

const char *actions[] = {
    "control",
    "monitor",
    "manipulate",
    "exploit",
    "distract",
    "experiment on",
    "suppress",
    "brainwash",
    "invade",
    "finance"
};

const char *outcomes[] = {
    "the end of humanity.",
    "your mind will be wiped clean.",
    "you will never see your loved ones again.",
    "the truth will never be revealed.",
    "a new world order will rise.",
    "social chaos will ensue.",
    "you'll be left alone in the dark.",
    "an awakening will never happen.",
    "they will take the earth.",
    "total control of the population."
};

void generate_conspiracy_theory(char *theory) {
    // Randomly select a subject, action, and outcome
    int subject_idx = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int action_idx = rand() % (sizeof(actions) / sizeof(actions[0]));
    int outcome_idx = rand() % (sizeof(outcomes) / sizeof(outcomes[0]));

    // Compose the conspiracy theory
    sprintf(theory, "It is said that %s %s to %s", subjects[subject_idx], actions[action_idx], outcomes[outcome_idx]);
}

int main() {
    srand(time(NULL));  // Seed for random number generation
    char conspiracy_theory[MAX_LENGTH];

    printf("Random Conspiracy Theory Generator\n");
    printf("===================================\n");
    
    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_conspiracy_theory(conspiracy_theory);
        printf("Theory %d: %s\n", i + 1, conspiracy_theory);
    }

    return 0;
}