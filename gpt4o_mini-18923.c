//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define SEQUENCING_READS 100
#define READ_LENGTH 50
#define ALPHA_SIZE 4

const char nucleotides[ALPHA_SIZE] = {'A', 'T', 'C', 'G'};

// Function to generate a random genome sequence
void generate_random_genome(char *genome, int length) {
    for (int i = 0; i < length; i++) {
        genome[i] = nucleotides[rand() % ALPHA_SIZE];
    }
    genome[length] = '\0'; // Null terminate the genome string
}

// Function to simulate sequencing reads from the genome
void simulate_sequencing_reads(const char *genome, char reads[SEQUENCING_READS][READ_LENGTH + 1]) {
    int genome_length = strlen(genome);
    for (int i = 0; i < SEQUENCING_READS; i++) {
        int start_index = rand() % (genome_length - READ_LENGTH);
        for (int j = 0; j < READ_LENGTH; j++) {
            reads[i][j] = genome[start_index + j];
        }
        reads[i][READ_LENGTH] = '\0'; // Null terminate each read string
    }
}

// Function to display the generated genome sequence
void display_genome(const char *genome) {
    printf("Generated Genome Sequence:\n%s\n\n", genome);
}

// Function to display the sequencing reads
void display_sequencing_reads(char reads[SEQUENCING_READS][READ_LENGTH + 1]) {
    printf("Generated Sequencing Reads:\n");
    for (int i = 0; i < SEQUENCING_READS; i++) {
        printf("Read %2d: %s\n", i + 1, reads[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    
    char genome[MAX_GENOME_LENGTH + 1]; // Genome sequence
    char reads[SEQUENCING_READS][READ_LENGTH + 1]; // Sequencing reads

    // Generate a random genome of specified length
    int genome_length = (rand() % MAX_GENOME_LENGTH) + 1; // Ensure at least 1 nucleotide
    generate_random_genome(genome, genome_length);
    
    // Display the generated genome
    display_genome(genome);
    
    // Simulate the sequencing reads from the genome
    simulate_sequencing_reads(genome, reads);
    
    // Display the sequencing reads
    display_sequencing_reads(reads);

    // Artistic display ending
    printf("\n*** End of Genome Sequencing Simulation ***\n");
    printf("In the biological symphony, the strings of life are woven,\n");
    printf("As nucleotides dance, each sequence is lovingly spoken.\n");

    return 0;
}