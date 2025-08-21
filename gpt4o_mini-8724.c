//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_SUBJECTS 10
#define MAX_ADJECTIVES 10
#define MAX_VERBS 10
#define MAX_OBJECTS 10

// Structure to hold conspiracy theory components
typedef struct {
    char subjects[MAX_SUBJECTS][50];
    char adjectives[MAX_ADJECTIVES][50];
    char verbs[MAX_VERBS][50];
    char objects[MAX_OBJECTS][50];
} ConspiracyTheoryComponents;

// Function to initialize components
void initializeComponents(ConspiracyTheoryComponents *components) {
    strcpy(components->subjects[0], "aliens");
    strcpy(components->subjects[1], "government agents");
    strcpy(components->subjects[2], "dolphins");
    strcpy(components->subjects[3], "bigfoot");
    strcpy(components->subjects[4], "robots");
    strcpy(components->subjects[5], "celebrities");
    strcpy(components->subjects[6], "scientists");
    strcpy(components->subjects[7], "the moon");
    strcpy(components->subjects[8], "the Illuminati");
    strcpy(components->subjects[9], "time travelers");
    
    strcpy(components->adjectives[0], "secret");
    strcpy(components->adjectives[1], "mysterious");
    strcpy(components->adjectives[2], "hidden");
    strcpy(components->adjectives[3], "ancient");
    strcpy(components->adjectives[4], "forbidden");
    strcpy(components->adjectives[5], "ominous");
    strcpy(components->adjectives[6], "deranged");
    strcpy(components->adjectives[7], "feared");
    strcpy(components->adjectives[8], "untold");
    strcpy(components->adjectives[9], "catastrophic");

    strcpy(components->verbs[0], "control");
    strcpy(components->verbs[1], "manipulate");
    strcpy(components->verbs[2], "monitor");
    strcpy(components->verbs[3], "experiment on");
    strcpy(components->verbs[4], "infiltrate");
    strcpy(components->verbs[5], "enslave");
    strcpy(components->verbs[6], "deceive");
    strcpy(components->verbs[7], "silence");
    strcpy(components->verbs[8], "destroy");
    strcpy(components->verbs[9], "brainwash");

    strcpy(components->objects[0], "humanity");
    strcpy(components->objects[1], "the environment");
    strcpy(components->objects[2], "technology");
    strcpy(components->objects[3], "minds");
    strcpy(components->objects[4], "the economy");
    strcpy(components->objects[5], "wildlife");
    strcpy(components->objects[6], "the internet");
    strcpy(components->objects[7], "future generations");
    strcpy(components->objects[8], "the stock market");
    strcpy(components->objects[9], "our freedoms");
}

// Function to generate a random conspiracy theory
void generateTheory(ConspiracyTheoryComponents *components) {
    // Get random components
    int subjectIndex = rand() % MAX_SUBJECTS;
    int adjectiveIndex = rand() % MAX_ADJECTIVES;
    int verbIndex = rand() % MAX_VERBS;
    int objectIndex = rand() % MAX_OBJECTS;

    // Create a theory
    printf("Theory: The %s %s %s to %s.\n", 
           components->adjectives[adjectiveIndex], 
           components->subjects[subjectIndex], 
           components->verbs[verbIndex], 
           components->objects[objectIndex]);
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Initialize conspiracy theory components
    ConspiracyTheoryComponents components;
    initializeComponents(&components);

    // Print a set number of theories
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating 10 random theories...\n");
    
    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory(&components);
    }

    return 0;
}