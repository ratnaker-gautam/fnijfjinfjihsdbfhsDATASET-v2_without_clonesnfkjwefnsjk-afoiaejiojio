//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_GENOME_LENGTH 1000
#define NUM_SEQUENCES 5
#define SEQUENCE_LENGTH 100

// Function prototypes
char random_nucleotide();
void generate_genome(char *genome, int length);
void output_genome_info(char *genome);
void simulate_sequencing(char *genome, int length);

int main() {
    srand(time(0)); // Seed the random number generator
    
    char genome[MAX_GENOME_LENGTH];
    generate_genome(genome, MAX_GENOME_LENGTH);

    output_genome_info(genome);

    for(int i = 0; i < NUM_SEQUENCES; i++) {
        printf("\nSimulating sequencing for genome sequence %d:\n", i + 1);
        simulate_sequencing(genome, SEQUENCE_LENGTH);
    }

    return 0;
}

// Function to generate a random nucleotide
char random_nucleotide() {
    int rand_num = rand() % 4;
    switch(rand_num) {
        case 0: return 'A';
        case 1: return 'T';
        case 2: return 'C';
        case 3: return 'G';
        default: return 'A'; // Default case (shouldn't happen)
    }
}

// Function to generate a random genome sequence of given length
void generate_genome(char *genome, int length) {
    for(int i = 0; i < length; i++) {
        genome[i] = random_nucleotide();
    }
    genome[length] = '\0'; // Null terminate the string
}

// Function to output genome information
void output_genome_info(char *genome) {
    printf("Generated Genome Sequence (%d bp):\n%s\n", MAX_GENOME_LENGTH, genome);
}

// Function to simulate sequencing process
void simulate_sequencing(char *genome, int length) {
    char sequenced[SEQUENCE_LENGTH + 1]; // Array to hold the sequenced substring
    for(int i = 0; i < length; i++) {
        sequenced[i] = genome[rand() % MAX_GENOME_LENGTH]; // Randomly select from the genome
    }
    sequenced[length] = '\0'; // Null terminate the sequenced string

    // Simulating potential errors in sequencing
    for(int i = 0; i < length; i++) {
        if (rand() % 10 < 2) { // ~20% chance of mutation
            sequenced[i] = random_nucleotide(); // Introduce a mutation
        }
    }

    printf("Sequenced Genome: %s\n", sequenced);
    printf("Original Genome:   %s\n", genome);
    
    int mutations = 0;
    for(int i = 0; i < length; i++) {
        if (sequenced[i] != genome[i]) {
            mutations++;
        }
    }
    
    printf("Number of mutations detected: %d\n", mutations);
}