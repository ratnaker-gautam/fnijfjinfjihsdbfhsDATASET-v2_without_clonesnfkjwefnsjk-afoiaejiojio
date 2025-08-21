//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

// Function Prototypes
void generateConspiracyTheory(char *theory, const char **elements, int count);
void getRandomTheory(char *theory, const char theories[][MAX_LENGTH], int count);
void generateUniqueTheories(char theories[][MAX_LENGTH], int count);

const char *subjects[] = {
    "aliens", "secret societies", "government agencies", "the media", "corporations", 
    "Big Pharma", "the Illuminati", "reptilian overlords", "time travelers", "fake news"
};

const char *verbs[] = {
    "control", "manipulate", "monitor", "experiment on", "suppress", 
    "brainwash", "eliminate", "distract", "kill off", "infiltrate"
};

const char *objects[] = {
    "our minds", "the weather", "the economy", "human DNA", "the internet", 
    "historical facts", "social media", "our food supply", "our health", "our children"
};

const char *locations[] = {
    "in Area 51", "in secret bases across the world", "underground", "on Mars", 
    "in your neighborhood", "within the pharmaceutical industry", "in plain sight", 
    "within the corporate boardrooms", "on the dark web", "in Washington D.C."
};

const char *closing_statements[] = {
    "Wake up, sheeple!", "It's all connected!", "You can't trust anyone!", 
    "The truth is out there!", "Do your own research!", "Follow the money!", 
    "Question everything!", "Just think about it!", "What are they hiding?", 
    "It's only going to get worse!"
};

int main() {
    srand(time(NULL)); // Seed for randomness
    char theories[MAX_THEORIES][MAX_LENGTH];

    // Generate unique conspiracy theories
    generateUniqueTheories(theories, MAX_THEORIES);

    // Print the generated theories
    printf("Random Conspiracy Theories:\n");
    for(int i = 0; i < MAX_THEORIES; i++) {
        printf("%d. %s\n", i + 1, theories[i]);
    }

    return 0;
}

// Function to generate a unique conspiracy theory
void generateConspiracyTheory(char *theory, const char **elements, int count) {
    int subIdx = rand() % (count / 4);
    int verbIdx = rand() % (count / 4);
    int objIdx = rand() % (count / 4);
    int locIdx = rand() % (count / 4);
    int closeIdx = rand() % (count / 4);

    sprintf(theory, "The %s %s %s %s. %s", 
            subjects[subIdx], verbs[verbIdx], objects[objIdx], locations[locIdx], 
            closing_statements[closeIdx]);
}

// Function to generate a number of unique conspiracy theories
void generateUniqueTheories(char theories[][MAX_LENGTH], int count) {
    for(int i = 0; i < count; i++) {
        char theory[MAX_LENGTH];
        generateConspiracyTheory(theory, subjects, sizeof(subjects) / sizeof(char *));
        strcpy(theories[i], theory);
    }
}