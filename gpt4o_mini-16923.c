//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define NUCLEOTIDES "ACGT"

// Function to generate a random nucleotide
char random_nucleotide() {
    return NUCLEOTIDES[rand() % 4];
}

// Function to create a random genome sequence
void generate_genome(char *genome, int length) {
    for (int i = 0; i < length; i++) {
        genome[i] = random_nucleotide();
    }
    genome[length] = '\0'; // Null-terminate the string
}

// Function to mutate a single nucleotide in the genome
void mutate_genome(char *genome, int position) {
    char original = genome[position];
    char new_nucleotide;
    do {
        new_nucleotide = random_nucleotide(); // Generate a new random nucleotide
    } while (new_nucleotide == original); // Ensure it's a different nucleotide
    genome[position] = new_nucleotide; // Introduce the mutation
}

// Function to visualize the genome
void visualize_genome(const char *genome, int length) {
    printf("Genome Sequence Visualization:\n");
    int line_length = 50; // Number of nucleotides per line
    for (int i = 0; i < length; i++) {
        putchar(genome[i]);
        if ((i + 1) % line_length == 0) {
            putchar('\n'); // New line after number of line_length nucleotides
        }
    }
    putchar('\n'); // Ending the visualization with a new line
}

// Function to find and count nucleotides
void count_nucleotides(const char *genome, int length, int *count) {
    for (int i = 0; i < length; i++) {
        switch (genome[i]) {
            case 'A': count[0]++; break;
            case 'C': count[1]++; break;
            case 'G': count[2]++; break;
            case 'T': count[3]++; break;
        }
    }
}

// Function to print nucleotide counts
void print_nucleotide_counts(const int *count) {
    printf("Nucleotide Counts:\n");
    printf("A: %d\n", count[0]);
    printf("C: %d\n", count[1]);
    printf("G: %d\n", count[2]);
    printf("T: %d\n", count[3]);
}

int main() {
    srand(time(NULL)); // Seed for randomness
    int genome_length = 100; // Length of the genome to generate
    char genome[MAX_GENOME_LENGTH + 1]; // Buffer for the genome sequence

    // Generate genome
    generate_genome(genome, genome_length);
    printf("Original Genome Sequence:\n");
    visualize_genome(genome, genome_length);

    // Mutate a few nucleotides
    for (int i = 0; i < 5; i++) {
        int position = rand() % genome_length;
        mutate_genome(genome, position);
    }
    printf("Mutated Genome Sequence:\n");
    visualize_genome(genome, genome_length);

    // Count nucleotides
    int nucleotide_count[4] = {0, 0, 0, 0}; // Count for A, C, G, T
    count_nucleotides(genome, genome_length, nucleotide_count);
    print_nucleotide_counts(nucleotide_count);

    return 0;
}