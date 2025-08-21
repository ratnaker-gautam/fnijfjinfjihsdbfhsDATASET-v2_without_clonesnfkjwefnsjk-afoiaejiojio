//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 10
#define BASES "ACGT"

void random_sequence(char *seq, int length) {
    for (int i = 0; i < length; i++) {
        seq[i] = BASES[rand() % 4];
    }
    seq[length] = '\0'; // Null-terminate the string
}

void introduce_mutation(char *seq) {
    int position = rand() % SEQUENCE_LENGTH;
    char original_base = seq[position];
    char new_base;

    do {
        new_base = BASES[rand() % 4];
    } while (new_base == original_base); // Ensure mutation

    seq[position] = new_base;
}

void print_sequence(const char *seq, int seq_number) {
    printf("Sequence %d: %s\n", seq_number, seq);
}

void save_sequences_to_file(const char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    FILE *file = fopen("genome_sequences.txt", "w");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        fprintf(file, "Sequence %d: %s\n", i, sequences[i]);
    }
    
    fclose(file);
}

void simulate_genome_sequencing() {
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];

    srand(time(NULL)); // Seed the random number generator

    // Generate random sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        random_sequence(sequences[i], SEQUENCE_LENGTH);
        introduce_mutation(sequences[i]); // Introduce some mutation
        print_sequence(sequences[i], i);
    }

    // Save sequences to a file
    save_sequences_to_file(sequences);
    printf("\nSequences saved to genome_sequences.txt\n");
}

int main() {
    printf("Starting Genome Sequencing Simulation...\n");
    simulate_genome_sequencing();
    printf("Simulation complete!\n");
    return 0;
}