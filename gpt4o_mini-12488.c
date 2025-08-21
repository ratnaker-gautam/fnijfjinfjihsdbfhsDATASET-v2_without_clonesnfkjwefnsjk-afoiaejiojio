//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 100
#define MAX_LENGTH 256

// Possible subjects, actions, and conclusions for conspiracy theories
const char* subjects[] = {
    "Aliens", "The Illuminati", "Big Pharma", "The Moon Landing", 
    "Lizard People", "Chemtrails", "Vaccines", "Time Travelers",
    "5G Technology", "Climate Change"
};

const char* actions[] = {
    "control", "monitor", "manipulate", "destroy", 
    "enslave", "silence", "deceive", "profit from", 
    "infiltrate", "influence"
};

const char* objects[] = {
    "the government", "our minds", "the economy", "the environment", 
    "the media", "the education system", "the stock market", "our dreams",
    "the internet", "the food supply"
};

const char* consequences[] = {
    "for global domination.", "to keep us docile.", 
    "to create a new world order.", "to eliminate competitors.", 
    "through mind control.", "to harvest our resources.", 
    "to maintain their power.", "to alter history.", 
    "for immortality.", "to prevent a revolution."
};

void generateConspiracyTheory(char* theory) {
    int subjectIndex = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int actionIndex = rand() % (sizeof(actions) / sizeof(actions[0]));
    int objectIndex = rand() % (sizeof(objects) / sizeof(objects[0]));
    int consequenceIndex = rand() % (sizeof(consequences) / sizeof(consequences[0]));
    
    sprintf(theory, "%s %s %s %s", subjects[subjectIndex], actions[actionIndex], objects[objectIndex], consequences[consequenceIndex]);
}

void saveToFile(const char* filename, const char* theories[], int count) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s\n", theories[i]);
    }
    
    fclose(file);
    printf("Saved %d theories to %s\n", count, filename);
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    
    char* theories[MAX_THEORIES];
    for (int i = 0; i < MAX_THEORIES; i++) {
        theories[i] = (char*) malloc(MAX_LENGTH * sizeof(char));
        generateConspiracyTheory(theories[i]);
        printf("%d: %s\n", i + 1, theories[i]);
    }
    
    // Save generated theories to a file
    saveToFile("conspiracy_theories.txt", theories, MAX_THEORIES);
    
    // Free allocated memory
    for (int i = 0; i < MAX_THEORIES; i++) {
        free(theories[i]);
    }
    
    return 0;
}