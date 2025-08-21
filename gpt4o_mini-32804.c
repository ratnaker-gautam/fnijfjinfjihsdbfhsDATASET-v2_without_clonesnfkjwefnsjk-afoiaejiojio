//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCES 10
#define SEQUENCE_LENGTH 20

const char *nucleotides = "ACGT";

void generateRandomSequence(char *sequence) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[SEQUENCE_LENGTH] = '\0'; // null-terminate the string
}

void printSequence(const char *sequence) {
    printf("🌟 DNA Sequence: %s\n", sequence);
}

void simulateSequencing(char *sequence, char *result) {
    // Just a playful way to "sequence", actually just copying
    strcpy(result, sequence);
    // We could simulate errors or mutations, but that's for a fancier app!
}

void printSequencingResult(const char *result) {
    printf("🔬 Sequenced Result: %s\n", result);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    printf("🎉 Welcome to the DNA Sequencing Simulator! 🎉\n");

    char sequences[MAX_SEQUENCES][SEQUENCE_LENGTH + 1]; // +1 for the null terminator
    char sequencedResults[MAX_SEQUENCES][SEQUENCE_LENGTH + 1];

    for (int i = 0; i < MAX_SEQUENCES; i++) {
        printf("\nGenerating sequence %d...\n", i + 1);
        generateRandomSequence(sequences[i]);
        printSequence(sequences[i]);

        printf("🤖 Simulating sequencing...\n");
        simulateSequencing(sequences[i], sequencedResults[i]);
        printSequencingResult(sequencedResults[i]);
    }

    printf("\n🎊 All sequences generated and sequenced! 🎊\n");

    // Optional: Summarize the results
    printf("\n📊 Summary of all generated sequences:\n");
    for (int i = 0; i < MAX_SEQUENCES; i++) {
        printf("Sequence %d: %s | Result: %s\n", i + 1, sequences[i], sequencedResults[i]);
    }

    printf("\n🎈 Thanks for using the DNA Sequencing Simulator! Until next time! 🎈\n");
    return 0;
}