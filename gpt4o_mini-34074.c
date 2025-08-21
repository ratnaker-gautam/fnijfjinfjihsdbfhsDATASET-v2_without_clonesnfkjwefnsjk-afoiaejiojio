//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CLAUSES 10
#define MAX_LENGTH 100

// Arrays of phrases for conspiracy theory generation
const char* subjects[] = {
    "aliens", "the government", "the Illuminati", "Bigfoot", 
    "lizard people", "Shakespeare", "the moon landing", "weather control",
    "mind control", "Freemasons"
};

const char* verbs[] = {
    "are manipulating", "have been hiding", "want to control", 
    "are using to distract", "are in cahoots with", "are actually",
    "created by", "are staging", "plan to unleash", "have infiltrated"
};

const char* objects[] = {
    "the media", "global warming", "pop culture", "social media", 
    "the economy", "historical events", "celebrities", "scientists", 
    "the internet", "your thoughts"
};

const char* conclusions[] = {
    "to distract us from the truth.", "to keep us under control.", 
    "to hide their true agenda.", "to keep us believing in falsehoods.", 
    "to cause societal chaos.", "to avoid getting caught.",
    "to elevate their power.", "to eliminate dissent.", 
    "to reshape history.", "to conduct experiments."
};

// Function to generate a random conspiracy theory
void generate_theory(char* theory) {
    int subject_index = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int verb_index = rand() % (sizeof(verbs) / sizeof(verbs[0]));
    int object_index = rand() % (sizeof(objects) / sizeof(objects[0]));
    int conclusion_index = rand() % (sizeof(conclusions) / sizeof(conclusions[0]));

    // Create the conspiracy theory sentence
    sprintf(theory, "The %s %s %s %s", subjects[subject_index], 
            verbs[verb_index], objects[object_index], conclusions[conclusion_index]);
}

// Function to run the conspiracy theory generator
void run_theory_generator() {
    char theory[MAX_LENGTH];
    int number_of_theories = 5;  // Number of theories to generate

    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Here are %d theories for you to ponder:\n\n", number_of_theories);
    
    for (int i = 0; i < number_of_theories; ++i) {
        generate_theory(theory);
        printf("%d. %s\n", i + 1, theory);
    }
}

// Main function
int main() {
    srand(time(NULL));  // Seed the random number generator
    run_theory_generator();  // Start the conspiracy theory generator
    return 0;
}