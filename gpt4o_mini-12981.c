//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_PHRASES 5
#define MAX_LENGTH 256

const char *subjects[MAX_THEORIES] = {
    "the moon landing",
    "climate change",
    "Bigfoot",
    "chemtrails",
    "the Titanic sinking",
    "the assassination of JFK",
    "9/11",
    "COVID-19",
    "aliens in Area 51",
    "the Loch Ness Monster"
};

const char *actions[MAX_PHRASES] = {
    "was a hoax designed to",
    "is being manipulated to",
    "is a distraction from",
    "poses a hidden agenda to",
    "covers up the truth about"
};

const char *entities[MAX_PHRASES] = {
    "the government",
    "the elite",
    "big corporations",
    "extraterrestrial beings",
    "ancient civilizations"
};

const char *goals[MAX_PHRASES] = {
    "control the population",
    "suppress knowledge of advanced technology",
    "create fear among the masses",
    "manipulate financial markets",
    "divert attention from real issues"
};

void generate_theory(char *theory) {
    // Randomly select components for the theory
    int subject_idx = rand() % MAX_THEORIES;
    int action_idx = rand() % MAX_PHRASES;
    int entity_idx = rand() % MAX_PHRASES;
    int goal_idx = rand() % MAX_PHRASES;

    // Construct the conspiracy theory
    snprintf(theory, MAX_LENGTH, "%s %s %s to %s.", 
             subjects[subject_idx], 
             actions[action_idx], 
             entities[entity_idx], 
             goals[goal_idx]);
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    char theory[MAX_LENGTH];

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating 5 unique conspiracy theories:\n\n");

    for (int i = 0; i < 5; i++) {
        generate_theory(theory);
        printf("Theory %d: %s\n", i + 1, theory);
    }

    printf("\nThank you for using the Random Conspiracy Theory Generator!\n");
    return 0;
}