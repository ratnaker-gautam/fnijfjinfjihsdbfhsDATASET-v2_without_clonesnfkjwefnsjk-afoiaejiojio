//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 10000
#define NUM_GENOMES 100

// Function to generate a random nucleotide
char random_nucleotide() {
    int r = rand() % 4;
    switch (r) {
        case 0: return 'A'; // Adenine
        case 1: return 'C'; // Cytosine
        case 2: return 'G'; // Guanine
        case 3: return 'T'; // Thymine
    }
    return 'N'; // Should never reach here
}

// Function to generate a random genome sequence
void generate_random_genome(char *genome, int length) {
    for (int i = 0; i < length; i++) {
        genome[i] = random_nucleotide();
    }
    genome[length] = '\0'; // Null-terminate the string
}

// Function to simulate sequencing a genome
void simulate_sequencing(char *genome, char *sequenced, int sequenced_length) {
    for (int i = 0; i < sequenced_length; i++) {
        sequenced[i] = genome[i]; // Copy the first sequenced_length nucleotides
    }
    sequenced[sequenced_length] = '\0'; // Null-terminate the string
}

// Function to calculate the GC content of a genome
double calculate_gc_content(const char *genome) {
    int g_count = 0;
    int c_count = 0;
    int total_count = 0;

    for (int i = 0; genome[i] != '\0'; i++) {
        if (genome[i] == 'G' || genome[i] == 'C') {
            if (genome[i] == 'G') g_count++;
            if (genome[i] == 'C') c_count++;
            total_count++;
        }
    }
    return total_count > 0 ? (double)(g_count + c_count) / total_count : 0.0;
}

// Function to print genome information
void print_genome_info(const char *genome, int id) {
    printf("Genome %d: %s\n", id, genome);
    printf("GC Content: %.2f%%\n\n", calculate_gc_content(genome) * 100);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char genomes[NUM_GENOMES][MAX_SEQUENCE_LENGTH + 1]; // Array to hold multiple genomes
    char sequenced[MAX_SEQUENCE_LENGTH + 1]; // Array to hold sequenced genome
    int genome_length = 1000; // Length of each genome

    // Generate random genomes
    printf("Generating random genomes...\n");
    for (int i = 0; i < NUM_GENOMES; i++) {
        generate_random_genome(genomes[i], genome_length);
        print_genome_info(genomes[i], i + 1);
    }

    // Simulate sequencing of the first genome (for demonstration)
    printf("Simulating sequencing for Genome 1...\n");
    int sequenced_length = 100; // Simulating a sequencing read of 100 nucleotides
    simulate_sequencing(genomes[0], sequenced, sequenced_length);
    printf("Sequenced (first 100 bases): %s\n", sequenced);
    
    return 0; // Program successful
}