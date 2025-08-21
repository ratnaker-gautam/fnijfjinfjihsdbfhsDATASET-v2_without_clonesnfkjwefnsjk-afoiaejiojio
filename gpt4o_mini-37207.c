//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define SEQUENCE_COUNT 10
#define MAX_MISMATCHES 5
#define SEQUENCE_LENGTH 100

// Function prototypes
void generate_random_sequence(char *sequence, int length);
void generate_genome(char genomes[SEQUENCE_COUNT][MAX_GENOME_LENGTH+1]);
void simulate_sequencing(char *original, char *read);
int count_mismatches(char *seq1, char *seq2, int length);
void display_sequences(char genomes[SEQUENCE_COUNT][MAX_GENOME_LENGTH+1]);

int main() {
    srand(time(NULL)); // Seed for random number generation

    char genomes[SEQUENCE_COUNT][MAX_GENOME_LENGTH + 1];
    generate_genome(genomes);
    
    printf("Generated Genomes:\n");
    display_sequences(genomes);

    printf("\nSimulating sequencing of the first genome:\n");
    char read[SEQUENCE_LENGTH + 1];
    simulate_sequencing(genomes[0], read);
    
    return 0;
}

void generate_random_sequence(char *sequence, int length) {
    const char nucleotides[] = "ACGT";
    
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4]; // Random nucleotide selection
    }
    sequence[length] = '\0'; // Null-terminate the string
}

void generate_genome(char genomes[SEQUENCE_COUNT][MAX_GENOME_LENGTH+1]) {
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        generate_random_sequence(genomes[i], MAX_GENOME_LENGTH);
    }
}

void simulate_sequencing(char *original, char *read) {
    int length = SEQUENCE_LENGTH < MAX_GENOME_LENGTH ? SEQUENCE_LENGTH : MAX_GENOME_LENGTH;
    
    // Generate a simulated sequencing read
    for (int i = 0; i < length; i++) {
        read[i] = original[i];
    }
    
    // Introduce random mismatches
    int mismatches = rand() % (MAX_MISMATCHES + 1);
    for (int i = 0; i < mismatches; i++) {
        int position = rand() % length;
        char new_nucleotide = "ACGT"[rand() % 4];
        read[position] = new_nucleotide; // Introduce a mismatch
    }
    read[length] = '\0'; // Null-terminate the string

    printf("Original Sequence: %s\n", original);
    printf("Sequencing Read:   %s\n", read);
    
    int mismatch_count = count_mismatches(original, read, length);
    printf("Number of Mismatches: %d\n", mismatch_count);
}

int count_mismatches(char *seq1, char *seq2, int length) {
    int count = 0;
    for (int i = 0; i < length; i++) {
        if (seq1[i] != seq2[i]) {
            count++;
        }
    }
    return count;
}

void display_sequences(char genomes[SEQUENCE_COUNT][MAX_GENOME_LENGTH+1]) {
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        printf("Genome %d: %s\n", i, genomes[i]);
    }
}