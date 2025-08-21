//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SEQUENCE_LENGTH 50
#define NUM_SEQUENCES 5

// Function prototypes
void generate_sequence(char *sequence);
void print_sequences(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH]);
char *simulate_genome_analysis(char *sequence);
void analyze_sequences(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH]);

int main() {
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH];

    // Seed for randomness
    srand(time(NULL));

    // Generate random DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_sequence(sequences[i]);
    }

    // Analyze the generated sequences
    analyze_sequences(sequences);

    return 0;
}

void generate_sequence(char *sequence) {
    const char *nucleotides = "ACGT";

    for (int i = 0; i < SEQUENCE_LENGTH - 1; i++) {
        sequence[i] = nucleotides[rand() % 4]; // Randomly choose A, C, G, T
    }
    sequence[SEQUENCE_LENGTH - 1] = '\0'; // Null-terminate string
}

void print_sequences(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH]) {
    printf("Generated DNA Sequences:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

char *simulate_genome_analysis(char *sequence) {
    // Just for entertainment, let’s pretend we analyze the sequence.
    // Here, we will simply count occurrences of 'A', 'C', 'G', 'T'.

    static char report[100];
    int count[4] = {0}; // A, C, G, T

    for (int i = 0; i < SEQUENCE_LENGTH - 1; i++) {
        switch (sequence[i]) {
            case 'A': count[0]++; break;
            case 'C': count[1]++; break;
            case 'G': count[2]++; break;
            case 'T': count[3]++; break;
        }
    }

    snprintf(report, sizeof(report), "Analysis Report:\nA: %d\nC: %d\nG: %d\nT: %d\n",
             count[0], count[1], count[2], count[3]);
    return report;
}

void analyze_sequences(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH]) {
    print_sequences(sequences);

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        char *report = simulate_genome_analysis(sequences[i]);
        printf("Analysis for Sequence %d:\n%s", i + 1, report);
        printf("---------------------------------\n");
    }
}