//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_DESC_LENGTH 256
#define MAX_ELEMENT_LENGTH 30

const char *subjects[] = {
    "aliens", "government", "the moon landing", "Bigfoot", 
    "flat earth", "vaccines", "Hollywood", "the internet", 
    "the ancient pyramids", "global warming"
};

const char *actions[] = {
    "control", "manipulate", "observe", "experiment on", 
    "monitor", "exploit", "brainwash", "silence", 
    "distract", "infiltrate"
};

const char *methods[] = {
    "with advanced technology", "using mind control", 
    "through social media manipulation", "by altering historical records", 
    "via secret treaties", "under the cover of darkness", 
    "through ancient rituals", "by creating fake news", 
    "using psychological tactics", "by sending spies"
};

const char *locations[] = {
    "Area 51", "the Bermuda Triangle", "the Vatican", 
    "the Pentagon", "a hidden base in Antarctica", 
    "the depths of the ocean", "the moon", 
    "underground tunnels", "the shadow government", 
    "a secret laboratory"
};

const char *consequences[] = {
    "to establish dominion over humanity", 
    "to alter the course of history", 
    "for economic gain", "to distract the public", 
    "to prepare for an impending invasion", 
    "to uphold a false reality", 
    "to control the narrative", 
    "to create a new world order", 
    "to hide the truth about our origins", 
    "to keep the masses in ignorance"
};

// Function to generate a random conspiracy theory
void generateTheory(char *theory) {
    int subjectIndex = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int actionIndex = rand() % (sizeof(actions) / sizeof(actions[0]));
    int methodIndex = rand() % (sizeof(methods) / sizeof(methods[0]));
    int locationIndex = rand() % (sizeof(locations) / sizeof(locations[0]));
    int consequenceIndex = rand() % (sizeof(consequences) / sizeof(consequences[0]));

    snprintf(theory, MAX_DESC_LENGTH,
             "It is believed that %s are trying to %s %s %s, "
             "all %s.",
             subjects[subjectIndex],
             actions[actionIndex],
             methods[methodIndex],
             locations[locationIndex],
             consequences[consequenceIndex]);
}

// Function to display a conspiracy theory
void displayTheory(const char *theory) {
    printf("Conspiracy Theory:\n");
    printf("%s\n\n", theory);
}

int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));
    
    // Array to hold conspiracy theories
    char theories[MAX_THEORIES][MAX_DESC_LENGTH];

    // Generate multiple conspiracy theories
    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory(theories[i]);
        displayTheory(theories[i]);
    }

    return 0;
}