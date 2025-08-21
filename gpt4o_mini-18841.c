//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1000
#define NUM_SEQUENCES 10

// Define a structure to represent a DNA sequence
typedef struct {
    char id[20];
    char sequence[MAX_LENGTH];
    int length;
} DNASequence;

// Function prototypes
void generate_random_sequence(DNASequence *seq);
void print_sequence(const DNASequence *seq);
void mutate_sequence(DNASequence *seq);
void simulate_sequencing(DNASequence *seq);

int main() {
    srand(time(NULL)); // Seed for random number generation

    DNASequence sequences[NUM_SEQUENCES];

    // Generate DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        sprintf(sequences[i].id, "Seq_%d", i + 1);
        generate_random_sequence(&sequences[i]);
        
        printf("Generated %s:\n", sequences[i].id);
        print_sequence(&sequences[i]);

        // Simulate sequencing
        simulate_sequencing(&sequences[i]);

        // Mutate sequence
        mutate_sequence(&sequences[i]);
        printf("Mutated %s:\n", sequences[i].id);
        print_sequence(&sequences[i]);
    }

    return 0;
}

// Function to generate a random DNA sequence
void generate_random_sequence(DNASequence *seq) {
    const char nucleotides[] = {'A', 'T', 'C', 'G'};
    seq->length = rand() % (MAX_LENGTH - 1) + 1; // Length between 1 and MAX_LENGTH
    for (int i = 0; i < seq->length; i++) {
        seq->sequence[i] = nucleotides[rand() % 4]; // Pick random nucleotide
    }
    seq->sequence[seq->length] = '\0'; // Null-terminate the string
}

// Function to print a DNA sequence
void print_sequence(const DNASequence *seq) {
    printf("%s: %s (Length: %d)\n", seq->id, seq->sequence, seq->length);
}

// Function to mutate a DNA sequence
void mutate_sequence(DNASequence *seq) {
    if (seq->length == 0) return;

    // Randomly select a position to mutate
    int position = rand() % seq->length;
    const char nucleotides[] = {'A', 'T', 'C', 'G'};
    
    // Change current nucleotide to a different one
    char current = seq->sequence[position];
    char new_nucleotide;
    do {
        new_nucleotide = nucleotides[rand() % 4];
    } while (current == new_nucleotide); // Ensure it’s a different nucleotide

    seq->sequence[position] = new_nucleotide; // Mutate the nucleotide
}

// Function to simulate sequencing process
void simulate_sequencing(DNASequence *seq) {
    int num_reads = rand() % 5 + 1; // Random number of reads between 1 and 5
    printf("Simulating sequencing for %s with %d reads:\n", seq->id, num_reads);
    
    for (int i = 0; i < num_reads; i++) {
        // Take a random substring as a read
        int start = rand() % (seq->length);
        int read_length = rand() % (seq->length - start) + 1; // Valid read length
        char read[MAX_LENGTH];

        strncpy(read, seq->sequence + start, read_length);
        read[read_length] = '\0'; // Null-terminate the read string
        printf("Read %d: %s (Length: %d)\n", i + 1, read, read_length);
    }
}