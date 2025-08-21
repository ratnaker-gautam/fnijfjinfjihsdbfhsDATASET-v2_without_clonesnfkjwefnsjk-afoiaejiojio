//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONSPIRACIES 10
#define MAX_LENGTH 256

void loadConspiracies(char conspiracyList[MAX_CONSPIRACIES][MAX_LENGTH]) {
    strcpy(conspiracyList[0], "The moon landing was staged by Hollywood.");
    strcpy(conspiracyList[1], "Lizard people control the world from underground lairs.");
    strcpy(conspiracyList[2], "The government is using weather control technology.");
    strcpy(conspiracyList[3], "Aliens have infiltrated human society as world leaders.");
    strcpy(conspiracyList[4], "Global warming is a hoax to control the population.");
    strcpy(conspiracyList[5], "The 5G network is a tool for mind control.");
    strcpy(conspiracyList[6], "Big Pharma is suppressing cures for profit.");
    strcpy(conspiracyList[7], "The Illuminati controls the world's music industry.");
    strcpy(conspiracyList[8], "Time travel is real, but governments keep it secret.");
    strcpy(conspiracyList[9], "Dinosaurs never existed; they were made up by fossil hoarders.");
}

void loadEvidence(char evidenceList[MAX_CONSPIRACIES][MAX_LENGTH]) {
    strcpy(evidenceList[0], "Documents leaked from an anonymous source indicate a film set.");
    strcpy(evidenceList[1], "Credible sightings reported by people in all major countries.");
    strcpy(evidenceList[2], "Whistleblowers confirm experiments to manipulate climate.");
    strcpy(evidenceList[3], "Unexplained phenomena reported by former military personnel.");
    strcpy(evidenceList[4], "Studies financed by corporations that benefit from fear-mongering.");
    strcpy(evidenceList[5], "Social media trends indicating significant mind shifts.");
    strcpy(evidenceList[6], "Scientists mysteriously disappearing after releasing alternate cures.");
    strcpy(evidenceList[7], "Patterns in music lyrics that signal hidden messages.");
    strcpy(evidenceList[8], "Top-secret government files showing changes in timelines.");
    strcpy(evidenceList[9], "Fossil records manipulated by vested interests to promote certain views.");
}

void randomizeOrder(int *order, int size) {
    for (int i = 0; i < size; i++) {
        order[i] = i;
    }
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }
}

void printConspiracyTheory(char conspiracyList[MAX_CONSPIRACIES][MAX_LENGTH], 
                            char evidenceList[MAX_CONSPIRACIES][MAX_LENGTH],
                            int *order, int size) {
    for (int i = 0; i < size; i++) {
        int index = order[i];
        printf("Conspiracy Theory: %s\n", conspiracyList[index]);
        printf("Evidence: %s\n", evidenceList[index]);
        printf("-------------------------------\n");
    }
}

int main() {
    srand(time(NULL));

    char conspiracyList[MAX_CONSPIRACIES][MAX_LENGTH];
    char evidenceList[MAX_CONSPIRACIES][MAX_LENGTH];
    int order[MAX_CONSPIRACIES];

    loadConspiracies(conspiracyList);
    loadEvidence(evidenceList);
    
    randomizeOrder(order, MAX_CONSPIRACIES);

    printf("Welcome to the C Random Conspiracy Theory Generator!\n\n");
    printf("Here are some new conspiracy theories for you to ponder:\n");
    printf("========================================\n");

    printConspiracyTheory(conspiracyList, evidenceList, order, MAX_CONSPIRACIES);
    
    printf("Remember, always question what you know, and dig deeper!\n");

    return 0;
}