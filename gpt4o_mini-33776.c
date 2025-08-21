//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10
#define ALPHABET "ACGT"

void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = ALPHABET[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the sequence
}

double compute_similarity(const char *seq1, const char *seq2) {
    int match_count = 0;
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (seq1[i] == seq2[i]) {
            match_count++;
        }
    }
    return (double)match_count / SEQUENCE_LENGTH;
}

void simulate_genome_sequencing() {
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];
    double similarities[NUM_SEQUENCES][NUM_SEQUENCES];

    srand(time(NULL));

    // Generate random DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_sequence(sequences[i], SEQUENCE_LENGTH);
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }

    // Calculate similarities
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        for (int j = 0; j < NUM_SEQUENCES; j++) {
            if (i != j) {
                similarities[i][j] = compute_similarity(sequences[i], sequences[j]);
            } else {
                similarities[i][j] = 1.0; // Self similarity
            }
        }
    }

    // Print similarity matrix
    printf("\nSimilarity Matrix:\n");
    printf("      ");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Seq%d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Seq%d: ", i + 1);
        for (int j = 0; j < NUM_SEQUENCES; j++) {
            printf("%.2f ", similarities[i][j]);
        }
        printf("\n");
    }
}

void introduce_mutation(char *sequence, double mutation_rate) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (((double)rand() / RAND_MAX) < mutation_rate) {
            char original = sequence[i];
            char new_nucleotide = ALPHABET[rand() % 4];
            sequence[i] = new_nucleotide != original ? new_nucleotide : (new_nucleotide + 1) % 4; 
        }
    }
}

void run_mutation_simulation() {
    char original_sequence[SEQUENCE_LENGTH + 1];
    generate_random_sequence(original_sequence, SEQUENCE_LENGTH);
    printf("Original Sequence: %s\n", original_sequence);
    
    double mutation_rate = 0.05; // 5% chance of mutation per nucleotide
    introduce_mutation(original_sequence, mutation_rate);
    printf("Mutated Sequence:  %s\n", original_sequence);
}

int main() {
    printf("Welcome to the C Genome Sequencing Simulator!\n");
    simulate_genome_sequencing();
    printf("\n--- Mutation Simulation ---\n");
    run_mutation_simulation();
    
    return 0;
}