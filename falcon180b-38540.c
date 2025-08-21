//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000000
#define MAX_READ_LENGTH 100

// Function to generate a random DNA sequence of given length
void generate_dna(char* seq, int len) {
    const char bases[] = "ACGT";
    srand(time(NULL)); // Seed the random number generator with current time
    for (int i = 0; i < len; i++) {
        seq[i] = bases[rand() % 4];
    }
    seq[len] = '\0'; // Add null terminator at the end of the string
}

// Function to print a DNA sequence in a formatted manner
void print_dna(char* seq, int len) {
    for (int i = 0; i < len; i += 80) {
        printf("%s\n", seq + i);
    }
}

// Function to simulate shotgun sequencing and assemble the genome
void shotgun_sequencing(char* genome, int genome_length, char** reads, int num_reads, int read_length) {
    for (int i = 0; i < num_reads; i++) {
        int start_pos = rand() % genome_length;
        int read_len = rand() % (read_length + 1);
        if (read_len > genome_length - start_pos) {
            read_len = genome_length - start_pos;
        }
        strncpy(reads[i], genome + start_pos, read_len);
        reads[i][read_len] = '\0';
    }
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Define the genome to be sequenced
    char genome[MAX_GENOME_LENGTH];
    generate_dna(genome, MAX_GENOME_LENGTH);

    // Define parameters for shotgun sequencing
    int num_reads = 1000;
    int read_length = 100;

    // Allocate memory for the reads
    char** reads = malloc(num_reads * sizeof(char*));
    for (int i = 0; i < num_reads; i++) {
        reads[i] = malloc(read_length * sizeof(char));
    }

    // Perform shotgun sequencing
    shotgun_sequencing(genome, MAX_GENOME_LENGTH, reads, num_reads, read_length);

    // Print the reads
    for (int i = 0; i < num_reads; i++) {
        printf("Read %d: ", i + 1);
        print_dna(reads[i], strlen(reads[i]));
    }

    // Deallocate memory
    for (int i = 0; i < num_reads; i++) {
        free(reads[i]);
    }
    free(reads);

    return 0;
}