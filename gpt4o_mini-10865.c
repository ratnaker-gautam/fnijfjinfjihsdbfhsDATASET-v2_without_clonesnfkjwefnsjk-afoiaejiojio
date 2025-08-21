//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define BUFFER_SIZE 256

// Arrays holding parts of conspiracy theories
const char *subjects[] = {
    "the moon landing",
    "Bigfoot",
    "the lost city of Atlantis",
    "lizard people",
    "the Bermuda Triangle",
    "5G technology",
    "the Illuminati",
    "crop circles",
    "cryptocurrency",
    "the Loch Ness Monster"
};

const char *verbs[] = {
    "is an elaborate hoax",
    "is actually controlled by AI",
    "was created by the government",
    "is trying to distract us from the truth",
    "is part of a secret experiment",
    "is secretly true",
    "is connected to a secret society",
    "is a diversion from climate change",
    "was covered up for years",
    "is linked to alien life"
};

const char *objects[] = {
    "to control humanity",
    "to prevent us from discovering the truth",
    "to harvest our energy",
    "to alter our memory",
    "to create a new world order",
    "to manipulate us through fear",
    "to conduct secret experiments",
    "to cover up the real issue",
    "to distract us from the economy",
    "to maintain control over global resources"
};

// Function to generate a random conspiracy theory
void generate_theory(char *theory) {
    int subject_index = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int verb_index = rand() % (sizeof(verbs) / sizeof(verbs[0]));
    int object_index = rand() % (sizeof(objects) / sizeof(objects[0]));

    sprintf(theory, "It is believed that %s %s %s.", subjects[subject_index], verbs[verb_index], objects[object_index]);
}

// Function to display the conspiracy theories artistically
void display_theories() {
    char theory[BUFFER_SIZE];
    printf("\n🌌 Welcome to the Conspiracy Theory Generator! 🌌\n\n");
    
    for(int i = 0; i < MAX_THEORIES; i++) {
        generate_theory(theory);
        printf("🌀 Theory %d: %s\n", i + 1, theory);
    }
    
    printf("\n🔍 These theories may be fictional, but they spark the imagination! 🔍\n\n");
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    // Artistic display
    printf("🎨~~~~~~~~~~~~~~~~~~~🎨\n");
    printf("🎨 Conspiracy           🎨\n");
    printf("🎨 Theory Generator     🎨\n");
    printf("🎨~~~~~~~~~~~~~~~~~~~🎨\n");
    
    display_theories();
    
    return 0;
}