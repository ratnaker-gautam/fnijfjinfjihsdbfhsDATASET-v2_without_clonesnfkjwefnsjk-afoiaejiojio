//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10

const char *nucleotides = "ACGT";

void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0';
}

void print_sequence(const char *sequence) {
    printf("%s\n", sequence);
}

void simulate_genome_sequencing() {
    char *genome = (char *)malloc(MAX_GENOME_LENGTH * sizeof(char));
    if (genome == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    // Generate random genome
    generate_random_sequence(genome, MAX_GENOME_LENGTH - 1);

    // Simulate sequencing with overlapping reads
    char **sequences = (char **)malloc(NUM_SEQUENCES * sizeof(char *));
    if (sequences == NULL) {
        free(genome);
        fprintf(stderr, "Memory allocation for sequences failed\n");
        exit(1);
    }

    // Generate multiple overlapping sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        sequences[i] = (char *)malloc((SEQUENCE_LENGTH + 1) * sizeof(char));
        if (sequences[i] == NULL) {
            free(genome);
            for (int j = 0; j < i; j++) {
                free(sequences[j]);
            }
            free(sequences);
            fprintf(stderr, "Memory allocation for sequence %d failed\n", i);
            exit(1);
        }

        int start_pos = rand() % (MAX_GENOME_LENGTH - SEQUENCE_LENGTH);
        strncpy(sequences[i], genome + start_pos, SEQUENCE_LENGTH);
        sequences[i][SEQUENCE_LENGTH] = '\0';
    }

    // Print the simulated genome and sequences
    printf("Simulated Genome Sequence:\n");
    print_sequence(genome);
    printf("\nGenerated Overlapping Sequences:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        print_sequence(sequences[i]);
    }

    // Clean up memory
    free(genome);
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        free(sequences[i]);
    }
    free(sequences);
}

int main() {
    srand(time(NULL));
    simulate_genome_sequencing();
    return 0;
}