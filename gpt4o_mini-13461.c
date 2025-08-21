//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 256
#define MAX_THEORIES 10
#define MAX_ELEMENTS 5

const char *subjects[] = {
    "aliens", "the government", "big corporations", "the pharmaceutical industry", 
    "climate scientists", "social media", "the banking system", "celebrities", 
    "the military", "ancient civilizations"
};

const char *actions[] = {
    "are manipulating", "want to control", "are hiding", "created", 
    "are planning to deceive", "infiltrated", "are behind", "are funding", 
    "are testing", "would benefit from"
};

const char *effects[] = {
    "the weather", "our thoughts", "the food we eat", "the information we receive", 
    "global health", "our economy", "education systems", "our relationships", 
    "the energy crisis", "political elections"
};

const char *methods[] = {
    "through technology", "using psychological tactics", "backed by research", 
    "by creating false narratives", "via hidden messages", "with secret experiments", 
    "through social engineering", "using fabricated data", "via media manipulation", 
    "by funding think tanks"
};

const char *conclusions[] = {
    "to maintain their power.", "to profit from our fears.", 
    "to distract us from the truth.", "to create dependency.", 
    "to initiate a new world order.", "to ensure their agenda prevails.", 
    "to cover up their failures.", "to silence dissent.", 
    "to extract resources more efficiently.", "to reduce population."
};

void generateTheory(char *theory) {
    // Randomly select elements to form a conspiracy theory
    const char *subject = subjects[rand() % (sizeof(subjects) / sizeof(subjects[0]))];
    const char *action = actions[rand() % (sizeof(actions) / sizeof(actions[0]))];
    const char *effect = effects[rand() % (sizeof(effects) / sizeof(effects[0]))];
    const char *method = methods[rand() % (sizeof(methods) / sizeof(methods[0]))];
    const char *conclusion = conclusions[rand() % (sizeof(conclusions) / sizeof(conclusions[0]))];

    // Format the generated conspiracy theory
    snprintf(theory, MAX_LEN, "Theory: %s %s %s %s %s", subject, action, effect, method, conclusion);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating %d unique conspiracy theories...\n", MAX_THEORIES);
    
    for (int i = 0; i < MAX_THEORIES; i++) {
        char theory[MAX_LEN];
        generateTheory(theory);
        printf("%s\n", theory);
    }

    printf("Don't forget to question everything!\n");
    return 0;
}