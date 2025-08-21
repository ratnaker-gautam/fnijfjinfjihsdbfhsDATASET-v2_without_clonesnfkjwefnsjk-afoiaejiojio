//GEMINI-pro DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Sherlock Holmes
// Dr. Watson's C Genome Sequencing Simulator

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WATSON_DNA_SIZE 10000
#define HOLMES_DNA_SIZE 1000

// Watson's DNA sequence
char WATSON_DNA[WATSON_DNA_SIZE];

// Holmes' DNA sequence
char HOLMES_DNA[HOLMES_DNA_SIZE];

// Initialize the DNA sequences
void initWatsonDNA() {
    for (int i = 0; i < WATSON_DNA_SIZE; i++) {
        WATSON_DNA[i] = rand() % 4 + 'A';
    }
}

void initHolmesDNA() {
    for (int i = 0; i < HOLMES_DNA_SIZE; i++) {
        HOLMES_DNA[i] = rand() % 4 + 'A';
    }
}

// Find the matches between the two DNA sequences
void findMatches() {
    int matches = 0;
    for (int i = 0; i < WATSON_DNA_SIZE; i++) {
        if (WATSON_DNA[i] == HOLMES_DNA[i]) {
            matches++;
        }
    }
    printf("Holmes' DNA matches Watson's DNA in %d positions.\n", matches);
}

// Print the DNA sequences
void printWatsonDNA() {
    printf("Watson's DNA:\n");
    for (int i = 0; i < WATSON_DNA_SIZE; i++) {
        printf("%c", WATSON_DNA[i]);
    }
    printf("\n");
}

void printHolmesDNA() {
    printf("Holmes' DNA:\n");
    for (int i = 0; i < HOLMES_DNA_SIZE; i++) {
        printf("%c", HOLMES_DNA[i]);
    }
    printf("\n");
}

// Main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Initialize the DNA sequences
    initWatsonDNA();
    initHolmesDNA();

    // Find the matches between the two DNA sequences
    findMatches();

    // Print the DNA sequences
    printf("Watson's DNA:\n");
    for (int i = 0; i < WATSON_DNA_SIZE; i++) {
        printf("%c", WATSON_DNA[i]);
    }
    printf("\n");

    printf("Holmes' DNA:\n");
    for (int i = 0; i < HOLMES_DNA_SIZE; i++) {
        printf("%c", HOLMES_DNA[i]);
    }
    printf("\n");

    return 0;
}