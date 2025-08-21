//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define MAX_READ_LENGTH 100
#define MAX_READ_COUNT 100
#define BASES "ACGT"

// Function to randomly generate a genome sequence
void generate_genome(char *genome, int length) {
    for (int i = 0; i < length; i++) {
        genome[i] = BASES[rand() % 4];
    }
    genome[length] = '\0';
}

// Function to simulate DNA sequencing reads from a genome
void generate_reads(char *genome, char reads[MAX_READ_COUNT][MAX_READ_LENGTH], int read_length, int read_count) {
    int genome_length = strlen(genome);
    for (int i = 0; i < read_count; i++) {
        int start_pos = rand() % (genome_length - read_length + 1);
        strncpy(reads[i], genome + start_pos, read_length);
        reads[i][read_length] = '\0';
    }
}

// Function to simulate a sequencing error
void introduce_errors(char *read, int error_rate) {
    for (int i = 0; i < strlen(read); i++) {
        if (rand() % 100 < error_rate) {
            char original_base = read[i];
            char new_base;
            do {
                new_base = BASES[rand() % 4];
            } while (new_base == original_base);
            read[i] = new_base;  // Introduce an error by replacing a base
        }
    }
}

// Function to print geometric statistics of the genome
void print_genome_statistics(char *genome) {
    int counts[4] = {0}; // A, C, G, T counts
    int total_length = strlen(genome);

    for (int i = 0; i < total_length; i++) {
        switch (genome[i]) {
            case 'A': counts[0]++; break;
            case 'C': counts[1]++; break;
            case 'G': counts[2]++; break;
            case 'T': counts[3]++; break;
        }
    }

    printf("Genome Statistics:\n");
    printf("Total Length: %d\n", total_length);
    printf("A count: %d (%.2f%%)\n", counts[0], (counts[0] / (float)total_length) * 100);
    printf("C count: %d (%.2f%%)\n", counts[1], (counts[1] / (float)total_length) * 100);
    printf("G count: %d (%.2f%%)\n", counts[2], (counts[2] / (float)total_length) * 100);
    printf("T count: %d (%.2f%%)\n", counts[3], (counts[3] / (float)total_length) * 100);
}

int main() {
    srand(time(NULL));

    char genome[MAX_GENOME_LENGTH + 1];
    int genome_length = 800;  // A chosen length for the genome
    generate_genome(genome, genome_length);

    int read_length = 50;       // Length of each read
    int read_count = 10;        // Number of reads to generate
    char reads[MAX_READ_COUNT][MAX_READ_LENGTH];

    generate_reads(genome, reads, read_length, read_count);

    printf("Generated Genome:\n%s\n\n", genome);
    print_genome_statistics(genome);

    int error_rate = 10; // Example error rate in percentage
    printf("\nGenerated Reads with Errors (after %d%% error rate):\n", error_rate);
    for (int i = 0; i < read_count; i++) {
        introduce_errors(reads[i], error_rate);
        printf("Read %d: %s\n", i + 1, reads[i]);
    }

    return 0;
}