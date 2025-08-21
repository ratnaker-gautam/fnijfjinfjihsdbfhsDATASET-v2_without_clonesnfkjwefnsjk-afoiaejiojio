//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_SIZE 1000
#define SEQUENCE_LEN 100

typedef struct {
    char *sequence;
    int length;
} Genome;

void generateRandomSequence(char *sequence, int length) {
    char nucleotides[] = {'A', 'T', 'C', 'G'};
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null terminate the string
}

void simulateGenomeSequencing(Genome *genome) {
    printf("Simulating genome sequencing...\n");
    printf("Original Genome: %s\n", genome->sequence);
    
    // Simulating some sequencing errors
    for (int i = 0; i < genome->length; i++) {
        if (rand() % 10 < 2) {
            // Introduce an error: replace with a random nucleotide
            char original = genome->sequence[i];
            char nucleotides[] = {'A', 'T', 'C', 'G'};
            genome->sequence[i] = nucleotides[rand() % 4];
            printf("Error at position %d: '%c' -> '%c'\n", i, original, genome->sequence[i]);
        }
    }
}

void saveGenomeToFile(const Genome *genome, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    fprintf(file, ">Simulated Genome\n%s\n", genome->sequence);
    fclose(file);
    printf("Genome saved to %s\n", filename);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Genome genome;
    genome.length = SEQUENCE_LEN;
    genome.sequence = (char *)malloc((genome.length + 1) * sizeof(char)); // +1 for null terminator

    if (genome.sequence == NULL) {
        perror("Failed to allocate memory for genome");
        return 1;
    }

    generateRandomSequence(genome.sequence, genome.length);
    
    printf("Generated Genome:\n%s\n", genome.sequence);
    
    simulateGenomeSequencing(&genome);

    // Save the final sequenced genome to a file
    saveGenomeToFile(&genome, "simulated_genome.txt");

    free(genome.sequence); // Clean up allocated memory
    return 0;
}