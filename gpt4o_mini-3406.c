//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define NUM_SEQUENCES 10
#define SEQUENCE_LENGTH 100

const char nucleotides[] = {'A', 'T', 'C', 'G'};

// Function to randomly generate a genome sequence
void generate_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        int rand_index = rand() % 4; // Randomly choose from A, T, C, G
        sequence[i] = nucleotides[rand_index];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate reading a portion of the genome
void simulate_reading(char *genome, int start, int length, char *read) {
    strncpy(read, genome + start, length);
    read[length] = '\0'; // Null-terminate the read
}

// Function to print the genome sequences
void print_sequences(char sequences[][SEQUENCE_LENGTH + 1], int num_sequences) {
    for (int i = 0; i < num_sequences; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char genome[MAX_GENOME_LENGTH + 1];
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];

    // Generate a random genome
    generate_sequence(genome, MAX_GENOME_LENGTH);
    printf("Generated Genome: %s\n", genome);

    // Simulate reading sequences from the genome
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int start_position = rand() % (MAX_GENOME_LENGTH - SEQUENCE_LENGTH);
        simulate_reading(genome, start_position, SEQUENCE_LENGTH, sequences[i]);
    }

    // Print the simulated reads
    printf("\nSimulated Genome Reads:\n");
    print_sequences(sequences, NUM_SEQUENCES);

    // Generate and print reverse complement of the genome
    char reverse_complement[MAX_GENOME_LENGTH + 1];
    for (int i = 0; i < MAX_GENOME_LENGTH; i++) {
        switch (genome[i]) {
            case 'A': reverse_complement[MAX_GENOME_LENGTH - 1 - i] = 'T'; break;
            case 'T': reverse_complement[MAX_GENOME_LENGTH - 1 - i] = 'A'; break;
            case 'C': reverse_complement[MAX_GENOME_LENGTH - 1 - i] = 'G'; break;
            case 'G': reverse_complement[MAX_GENOME_LENGTH - 1 - i] = 'C'; break;
        }
    }
    reverse_complement[MAX_GENOME_LENGTH] = '\0'; // Null-terminate

    printf("\nReverse Complement of Genome: %s\n", reverse_complement);

    // Calculate GC content in the genome
    int gc_count = 0;
    for (int i = 0; i < MAX_GENOME_LENGTH; i++) {
        if (genome[i] == 'G' || genome[i] == 'C') {
            gc_count++;
        }
    }
    float gc_content = (float)gc_count / MAX_GENOME_LENGTH * 100;
    printf("\nGC Content: %.2f%%\n", gc_content);

    return 0;
}