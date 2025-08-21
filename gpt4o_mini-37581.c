//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 100
#define MAX_FRAGMENTS 10

void generateRandomSequence(char *sequence, int length) {
    const char *nucleotides = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0';
}

void reverseComplement(char *sequence, char *revComp) {
    int len = strlen(sequence);
    for (int i = 0; i < len; i++) {
        switch (sequence[len - 1 - i]) {
            case 'A': revComp[i] = 'T'; break;
            case 'T': revComp[i] = 'A'; break;
            case 'C': revComp[i] = 'G'; break;
            case 'G': revComp[i] = 'C'; break;
            default: revComp[i] = 'N'; break; // For unknown nucleotide
        }
    }
    revComp[len] = '\0';
}

void printSequence(const char *label, const char *sequence) {
    printf("%s: %s\n", label, sequence);
}

int main() {
    srand(time(0)); // Seed the random number generator

    char fragments[MAX_FRAGMENTS][MAX_SEQUENCE_LENGTH + 1];
    char revComp[MAX_SEQUENCE_LENGTH + 1];
    int fragmentLength;

    printf("Welcome to Retro Genome Sequencing Simulator!\n");
    printf("Let's generate some random DNA fragments...\n");

    // Generate random DNA fragments
    for (int i = 0; i < MAX_FRAGMENTS; i++) {
        fragmentLength = (rand() % (MAX_SEQUENCE_LENGTH - 20)) + 20; // Fragments between 20 and 100 bases
        generateRandomSequence(fragments[i], fragmentLength);
    }

    printf("\nGenerated DNA Fragments:\n");
    for (int i = 0; i < MAX_FRAGMENTS; i++) {
        printSequence("Fragment", fragments[i]);
        
        // Generate reverse complement for each fragment
        reverseComplement(fragments[i], revComp);
        printSequence("Reverse Complement", revComp);
        printf("\n");
    }

    printf("Thank you for using the Retro Genome Sequencing Simulator!\n");
    return 0;
}