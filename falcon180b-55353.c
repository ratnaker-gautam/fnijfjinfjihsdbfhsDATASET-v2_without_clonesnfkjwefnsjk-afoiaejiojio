//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DNA_BASES 4
#define DNA_SEQ_LENGTH 100

// Function to generate a random DNA sequence
void generate_dna_sequence(char* seq) {
    for (int i = 0; i < DNA_SEQ_LENGTH; i++) {
        char base = 'A' + rand() % DNA_BASES;
        seq[i] = base;
    }
    seq[DNA_SEQ_LENGTH] = '\0';
}

// Function to print a DNA sequence
void print_dna_sequence(char* seq) {
    for (int i = 0; i < DNA_SEQ_LENGTH; i++) {
        printf("%c", seq[i]);
    }
    printf("\n");
}

// Function to simulate genome sequencing
void simulate_genome_sequencing(char* dna_sequence) {
    // Assume a 1% error rate in sequencing
    int num_errors = rand() % (DNA_SEQ_LENGTH / 100) + 1;

    for (int i = 0; i < num_errors; i++) {
        int error_position = rand() % DNA_SEQ_LENGTH;
        char error_base = 'A' + rand() % DNA_BASES;
        dna_sequence[error_position] = error_base;
    }
}

int main() {
    srand(time(NULL));

    char dna_sequence[DNA_SEQ_LENGTH + 1];
    generate_dna_sequence(dna_sequence);
    printf("Original DNA sequence:\n");
    print_dna_sequence(dna_sequence);

    simulate_genome_sequencing(dna_sequence);
    printf("Sequenced DNA with errors:\n");
    print_dna_sequence(dna_sequence);

    return 0;
}