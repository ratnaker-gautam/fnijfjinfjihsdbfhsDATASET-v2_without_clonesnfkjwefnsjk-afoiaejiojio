//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 100
#define MAX_TEXT_LENGTH 256

char* subjects[] = {
    "the moon landing",
    "climate change",
    "the election",
    "big tech companies",
    "the pharmaceutical industry",
    "5G technology",
    "aliens",
    "supermarkets",
    "the stock market",
    "social media",
    "vaccines",
    "global warming",
    "the government",
    "artificial intelligence",
    "secret societies"
};

char* actions[] = {
    "are not what they seem",
    "are controlled by hidden figures",
    "are a cover-up for something greater",
    "are linked to ancient prophecies",
    "involve high-level manipulation",
    "serve a purpose only a few understand",
    "are driven by profit rather than truth",
    "have ties to unexplained phenomena",
    "are systematically ignored",
    "are being covered up",
    "are influenced by foreign powers",
    "have been distorted through media",
    "are a result of a deep state operation",
    "are part of a larger experiment",
    "unravel a bigger plot that connects us all"
};

char* outcomes[] = {
    "to control the population's thoughts.",
    "to distract from more significant issues.",
    "to create chaos for profit.",
    "to establish a new world order.",
    "that could change history forever.",
    "that are hidden in plain sight.",
    "to keep the truth from being discovered.",
    "which could lead to unprecedented revelations.",
    "to manipulate the masses subconsciously.",
    "to create a manageble narrative.",
    "by rewriting history.",
    "to claim power over international markets.",
    "that threatens personal freedoms.",
    "leading to a more sinister agenda."
};

void generate_theory(char* theory) {
    int subject_index = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int action_index = rand() % (sizeof(actions) / sizeof(actions[0]));
    int outcome_index = rand() % (sizeof(outcomes) / sizeof(outcomes[0]));

    snprintf(theory, MAX_TEXT_LENGTH, "The theory that %s %s %s", subjects[subject_index], actions[action_index], outcomes[outcome_index]);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char theory[MAX_TEXT_LENGTH];
    generate_theory(theory);

    printf("Conspiracy Theory:\n%s\n", theory);

    return 0;
}