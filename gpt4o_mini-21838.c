//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

const char *subjects[] = {
    "aliens", "the government", "big pharma", 
    "the lizard people", "the moon landing", 
    "the flat earth society", "5G technology", 
    "the Illuminati", "climate change", "time travelers"
};

const char *actions[] = {
    "control", "manipulate", "suppress", 
    "experiment with", "monitor", "mislead", 
    "brainwash", "distract", "exploit", "create propaganda against"
};

const char *entities[] = {
    "the media", "world leaders", "scientists", 
    "celebrities", "corporations", "the UN", 
    "social media platforms", "your neighbors", "the elite"
};

const char *reasons[] = {
    "for their own gain", "to hide the truth", 
    "to prevent chaos", "to control the masses", 
    "to profit from the chaos", "to influence public opinion", 
    "to create a new world order", "as part of a secret agenda"
};

void generate_conspiracy_theory(char *theory) {
    int subject_index = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int action_index = rand() % (sizeof(actions) / sizeof(actions[0]));
    int entity_index = rand() % (sizeof(entities) / sizeof(entities[0]));
    int reason_index = rand() % (sizeof(reasons) / sizeof(reasons[0]));

    snprintf(theory, MAX_LENGTH, "It is said that %s %s %s %s.", 
             subjects[subject_index], 
             actions[action_index], 
             entities[entity_index], 
             reasons[reason_index]);
}

void print_conspiracy_theory(const char *theory) {
    printf("Conspiracy Theory: %s\n", theory);
}

int main() {
    srand(time(0));  // Seed the random number generator
    char theories[MAX_THEORIES][MAX_LENGTH];

    printf("Welcome to the C Random Conspiracy Theory Generator!\n");
    printf("Generating %d unique conspiracy theories...\n", MAX_THEORIES);

    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_conspiracy_theory(theories[i]);
        print_conspiracy_theory(theories[i]);
    }

    printf("Remember: The truth is out there!\n");
    return 0;
}