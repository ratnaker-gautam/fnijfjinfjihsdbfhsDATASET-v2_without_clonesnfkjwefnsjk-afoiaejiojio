//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_PHRASES 20
#define MAX_WORDS 50

const char* subjects[] = {
    "aliens", "Bigfoot", "the Illuminati", "the moon landing", "5G technology", 
    "time travelers", "government drones", "cryptids", "flat earthers", "secret societies"
};

const char* actions[] = {
    "control", "manipulate", "observe", "monitor", "alter", 
    "distract", "hide", "create", "terraform", "inhabit"
};

const char* objects[] = {
    "humanity", "technology", "the weather", "time", "history", 
    "the economy", "your thoughts", "memories", "the oceans", "the atmosphere"
};

const char* conclusions[] = {
    "for their own gain.", "to prevent us from knowing the truth.", 
    "because they're afraid of us.", "to maintain control.", 
    "to reshape our minds.", "to harvest our energy.", 
    "so we don't see the real world.", "to divert attention from their actions.", 
    "to keep us distracted.", "to manipulate our future."
};

void generate_theory() {
    // Select random indexes for each part of the theory
    int subject_index = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int action_index = rand() % (sizeof(actions) / sizeof(actions[0]));
    int object_index = rand() % (sizeof(objects) / sizeof(objects[0]));
    int conclusion_index = rand() % (sizeof(conclusions) / sizeof(conclusions[0]));
    
    // Construct the theory
    printf("Theory: %s %s %s %s\n",
           subjects[subject_index],
           actions[action_index],
           objects[object_index],
           conclusions[conclusion_index]);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("===============================================\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        printf("Generating theory %d...\n", i + 1);
        generate_theory();
        printf("\n");
    }

    printf("===============================================\n");
    printf("Remember: Not all theories are grounded in reality!\n");
    
    return 0;
}