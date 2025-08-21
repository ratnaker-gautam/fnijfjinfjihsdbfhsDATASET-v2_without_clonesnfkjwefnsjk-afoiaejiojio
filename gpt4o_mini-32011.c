//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 10000
#define NUM_GENOMES 5
#define SEQUENCE_LENGTH 100

// Function to generate a random DNA sequence
void generate_random_dna(char* sequence, int length) {
    const char bases[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = bases[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate sequencing a genome
void sequence_genome(char* genome) {
    printf("Sequencing the genome: %s\n", genome);
    for (int i = 0; i < strlen(genome); i += SEQUENCE_LENGTH) {
        char buffer[SEQUENCE_LENGTH + 1]; // Plus one for null terminator
        strncpy(buffer, genome + i, SEQUENCE_LENGTH);
        buffer[SEQUENCE_LENGTH] = '\0'; // Null-terminate the section
        printf("Read segment: %s\n", buffer);
    }
}

// Function to simulate and gather genomes
void simulate_genome_sequencing() {
    char genomes[NUM_GENOMES][MAX_GENOME_LENGTH + 1];

    srand(time(NULL)); // Seed the random number generator

    printf("Welcome to the Genome Sequencing Simulator!\n");
    printf("Generating random DNA sequences...\n");

    // Generate random genomes
    for (int i = 0; i < NUM_GENOMES; i++) {
        printf("Generating genome %d...\n", i + 1);
        generate_random_dna(genomes[i], rand() % (MAX_GENOME_LENGTH - 1) + 1);
    }

    printf("Generated genomes:\n");
    for (int i = 0; i < NUM_GENOMES; i++) {
        printf("Genome %d: %s\n", i + 1, genomes[i]);
    }

    // Sequence each genome
    printf("Now sequencing the generated genomes...\n");
    for (int i = 0; i < NUM_GENOMES; i++) {
        sequence_genome(genomes[i]);
    }

    printf("Sequencing complete! Happy DNA analyzing! 🎉\n");
}

int main() {
    simulate_genome_sequencing();
    return 0;
}