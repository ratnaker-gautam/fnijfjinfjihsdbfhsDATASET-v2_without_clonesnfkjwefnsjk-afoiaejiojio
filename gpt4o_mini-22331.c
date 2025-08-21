//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

// Function Declarations
void generate_conspiracy_theory(char *theory);

// Main Function
int main() {
    srand(time(NULL)); // Seed random number generator
    char theory[MAX_LENGTH];

    printf("Welcome to the Random Conspiracy Theory Generator!\n\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_conspiracy_theory(theory);
        printf("Conspiracy Theory #%d: %s\n", i + 1, theory);
    }

    return 0;
}

// Function to generate a random conspiracy theory
void generate_conspiracy_theory(char *theory) {
    // Various elements to build a theory
    const char *subjects[] = {
        "aliens",
        "the government",
        "big pharmaceutical companies",
        "the illuminati",
        "climate change activists",
        "social media giants",
        "time travelers",
        "the moon landing",
        "ancient civilizations",
        "artificial intelligence"
    };

    const char *actions[] = {
        "control",
        "manipulate",
        "observe",
        "experiment on",
        "suppress information about",
        "create distractions from",
        "monitor the activities of",
        "infiltrate",
        "brainwash",
        "affect the behavior of"
    };

    const char *consequences[] = {
        "using advanced technology.",
        "to create global chaos.",
        "in order to maintain power.",
        "while hiding the truth from the public.",
        "to prevent humanity from advancing.",
        "to alter reality as we know it.",
        "as part of a larger scheme.",
        "under the guise of benevolence.",
        "to mislead future generations.",
        "to establish a new world order."
    };

    // Randomly choose elements to create a unique theory
    int subject_index = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int action_index = rand() % (sizeof(actions) / sizeof(actions[0]));
    int consequence_index = rand() % (sizeof(consequences) / sizeof(consequences[0]));

    // Construct the conspiracy theory
    snprintf(theory, MAX_LENGTH,
             "It is believed that %s %s %s",
             subjects[subject_index],
             actions[action_index],
             consequences[consequence_index]);
}