//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_CLUES 5
#define CLUE_LENGTH 50

typedef struct {
    char clue[CLUE_LENGTH];
    int index;
} Clue;

Clue clues[NUM_CLUES] = {
    {"The butler is a suspect."},
    {"A broken vase was found."},
    {"Footprints lead to the garden."},
    {"The letter was unsigned."},
    {"A mysterious figure was seen at midnight."}
};

void *analyze_clue(void *arg) {
    Clue *clue = (Clue *)arg;

    // Simulate the thought process of Holmes
    printf("Analyzing clue %d: %s\n", clue->index, clue->clue);
    sleep(1); // Simulated thinking time

    // For the sake of mystery, we shall print a conclusion
    char *conclusion;
    if (strcmp(clue->clue, "The butler is a suspect.") == 0) {
        conclusion = "Conclusion: The butler must be investigated.";
    } else if (strcmp(clue->clue, "A broken vase was found.") == 0) {
        conclusion = "Conclusion: Perhaps a struggle occurred here.";
    } else if (strcmp(clue->clue, "Footprints lead to the garden.") == 0) {
        conclusion = "Conclusion: The garden holds the key.";
    } else if (strcmp(clue->clue, "The letter was unsigned.") == 0) {
        conclusion = "Conclusion: A careful planner, indeed.";
    } else if (strcmp(clue->clue, "A mysterious figure was seen at midnight.") == 0) {
        conclusion = "Conclusion: All clues point to a shadowy figure.";
    } else {
        conclusion = "Conclusion: No definitive link found.";
    }

    printf("Conclusion drawn for clue %d: %s\n", clue->index, conclusion);
    return NULL;
}

int main() {
    pthread_t threads[NUM_CLUES];
    for (int i = 0; i < NUM_CLUES; i++) {
        clues[i].index = i + 1; // 1-indexed for clarity
        if (pthread_create(&threads[i], NULL, analyze_clue, (void *)&clues[i]) != 0) {
            fprintf(stderr, "Error creating thread for clue %d\n", i + 1);
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_CLUES; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nAll clues analyzed. The case deepens!\n");

    return 0;
}