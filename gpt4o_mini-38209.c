//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_GENOME_LENGTH 1000
#define MAX_READ_LENGTH 100
#define NUM_READS 100
#define BASES "ACGT"

// Function to generate a random genome sequence
void generate_random_genome(char *genome, int length) {
    for (int i = 0; i < length; i++) {
        genome[i] = BASES[rand() % 4]; // Randomly pick A, C, G, or T
    }
    genome[length] = '\0'; // Null-terminate the string
}

// Function to generate reads from the genome
void generate_reads(const char *genome, char reads[NUM_READS][MAX_READ_LENGTH], int read_length) {
    for (int i = 0; i < NUM_READS; i++) {
        int start = rand() % (MAX_GENOME_LENGTH - read_length);
        strncpy(reads[i], genome + start, read_length);
        reads[i][read_length] = '\0'; // Null-terminate the read
    }
}

// Function to align reads to the genome and find their positions
void align_reads(const char *genome, char reads[NUM_READS][MAX_READ_LENGTH], int read_length) {
    for (int i = 0; i < NUM_READS; i++) {
        char *found = strstr(genome, reads[i]);
        if (found) {
            int position = found - genome; // Calculate the position of the read
            printf("Read %d: %s aligns at position %d\n", i + 1, reads[i], position);
        } else {
            printf("Read %d: %s does not align to the genome\n", i + 1, reads[i]);
        }
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    
    char genome[MAX_GENOME_LENGTH + 1];
    char reads[NUM_READS][MAX_READ_LENGTH + 1];

    // Generate a random genome of maximum length
    printf("Generating random genome of length %d...\n", MAX_GENOME_LENGTH);
    generate_random_genome(genome, MAX_GENOME_LENGTH);
    
    // Generate random reads from the genome
    printf("Generating %d random reads of length %d...\n", NUM_READS, MAX_READ_LENGTH);
    generate_reads(genome, reads, MAX_READ_LENGTH);
    
    // Align the generated reads to the generated genome
    printf("Aligning reads to the genome...\n");
    align_reads(genome, reads, MAX_READ_LENGTH);

    return 0;
}