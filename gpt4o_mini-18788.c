//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

// Arrays to hold parts of the conspiracy theory
const char *subjects[] = {
    "aliens",
    "the government",
    "Bigfoot",
    "time travelers",
    "reptilian overlords",
    "the Illuminati",
    "social media influencers",
    "vaccines",
    "secret societies",
    "climate change activists"
};

const char *actions[] = {
    "are hiding evidence about",
    "are secretly planning to control",
    "have been orchestrating events to distract us from",
    "are actually working with",
    "are involved in a cover-up regarding",
    "want to distract us from the real truth about",
    "have infiltrated major institutions to promote",
    "are manipulating data to support",
    "are staging fake events to influence",
    "are collaborating with robots to hide"
};

const char *theories[] = {
    "the true origins of humanity.",
    "the rise of artificial intelligence.",
    "the existence of a parallel universe.",
    "the hidden treasure of Atlantis.",
    "the reality of time travel.",
    "the connection between the moon landing and ancient civilizations.",
    "the secret to immortality that they don't want us to know.",
    "the truth about crop circles.",
    "the plan to turn humans into cyborgs.",
    "the links between fast food and mind control."
};

// Function to generate a random conspiracy theory
void generate_theory(char *buffer) {
    int subject_index = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int action_index = rand() % (sizeof(actions) / sizeof(actions[0]));
    int theory_index = rand() % (sizeof(theories) / sizeof(theories[0]));

    snprintf(buffer, MAX_LENGTH, 
        "It's been revealed that %s %s %s", 
        subjects[subject_index], 
        actions[action_index], 
        theories[theory_index]);
}

// Main function
int main() {
    char conspiracy_theory[MAX_LENGTH];
    srand(time(NULL)); // Seed the random number generator

    printf("Welcome to the Conspiracy Theory Generator!\n\n");
    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_theory(conspiracy_theory);
        printf("Conspiracy Theory %d: %s\n", i + 1, conspiracy_theory);
    }

    return 0;
}