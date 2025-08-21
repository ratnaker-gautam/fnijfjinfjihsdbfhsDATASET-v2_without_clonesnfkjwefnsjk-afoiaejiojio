//Falcon2-11B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: lively
#include <stdio.h>
#include <string.h>

int main() {
    // Declare variables
    char DNA[1000];
    char gene[1000];
    char reference[1000];
    char matches[1000];
    char mismatch[1000];
    char deletion[1000];
    char insertion[1000];

    // Input DNA sequence
    printf("Enter DNA sequence: ");
    fgets(DNA, 1000, stdin);

    // Find gene
    printf("Enter gene sequence: ");
    fgets(gene, 1000, stdin);

    // Find reference sequence
    printf("Enter reference sequence: ");
    fgets(reference, 1000, stdin);

    // Calculate matches, mismatches, deletions, and insertions
    int i, j;
    for (i = 0; i < strlen(DNA); i++) {
        for (j = 0; j < strlen(reference); j++) {
            if (DNA[i] == reference[j]) {
                matches[i] = 'M';
            } else {
                matches[i] = 'D';
            }
        }
    }
    for (i = 0; i < strlen(DNA); i++) {
        for (j = 0; j < strlen(gene); j++) {
            if (DNA[i] == gene[j]) {
                mismatch[i] = 'M';
            } else {
                mismatch[i] = 'D';
            }
        }
    }

    // Print results
    printf("Matches: ");
    for (i = 0; i < strlen(DNA); i++) {
        printf("%c", matches[i]);
    }
    printf("\nMismatches: ");
    for (i = 0; i < strlen(DNA); i++) {
        printf("%c", mismatch[i]);
    }
    printf("\nDeletions: ");
    for (i = 0; i < strlen(DNA); i++) {
        printf("%c", deletion[i]);
    }
    printf("\nInsertions: ");
    for (i = 0; i < strlen(DNA); i++) {
        printf("%c", insertion[i]);
    }
    printf("\n");

    return 0;
}