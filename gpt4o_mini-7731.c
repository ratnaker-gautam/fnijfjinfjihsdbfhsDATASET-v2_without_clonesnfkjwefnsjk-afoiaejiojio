//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 1000
#define MUTATION_RATE 0.01

// Function to generate a random DNA nucleotide
char generate_nucleotide() {
    int r = rand() % 4;
    switch (r) {
        case 0: return 'A';
        case 1: return 'C';
        case 2: return 'G';
        case 3: return 'T';
        default: return 'N'; // Should never happen
    }
}

// Function to generate a random genome sequence
void generate_genome_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = generate_nucleotide();
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to mutate the sequence
void mutate_sequence(char *sequence, int length, double mutation_rate) {
    for (int i = 0; i < length; i++) {
        if ((double)rand() / RAND_MAX < mutation_rate) {
            sequence[i] = generate_nucleotide(); // Mutate to a new nucleotide
        }
    }
}

// Function to calculate GC content
double calculate_gc_content(const char *sequence, int length) {
    int gc_count = 0;
    for (int i = 0; i < length; i++) {
        if (sequence[i] == 'G' || sequence[i] == 'C') {
            gc_count++;
        }
    }
    return (double)gc_count / length * 100; // Return percentage
}

// Function to print the genome sequence
void print_sequence(const char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        putchar(sequence[i]);
        if ((i + 1) % 50 == 0) { // Print a new line every 50 characters
            putchar('\n');
        }
    }
    putchar('\n');
}

// Main function to simulate genome sequencing
int main() {
    srand(time(NULL)); // Seed the random number generator
    
    char genome[SEQUENCE_LENGTH + 1]; // Sequence + null terminator
    generate_genome_sequence(genome, SEQUENCE_LENGTH);
    
    printf("Original Genome Sequence:\n");
    print_sequence(genome, SEQUENCE_LENGTH);
    
    mutate_sequence(genome, SEQUENCE_LENGTH, MUTATION_RATE);
    
    printf("Mutated Genome Sequence:\n");
    print_sequence(genome, SEQUENCE_LENGTH);
    
    double gc_content = calculate_gc_content(genome, SEQUENCE_LENGTH);
    printf("GC Content: %.2f%%\n", gc_content);
    
    return 0;
}