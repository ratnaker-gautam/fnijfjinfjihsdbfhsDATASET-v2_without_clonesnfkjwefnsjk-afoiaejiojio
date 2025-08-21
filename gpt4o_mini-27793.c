//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define MAX_SEQUENCE_LENGTH 100
#define NUMBER_OF_SEQUENCES 10

void generate_random_sequence(char *sequence, int length) {
    const char nucleotides[] = {'A', 'C', 'G', 'T'};
    for (int i = 0; i < length; ++i) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

void write_genome_to_file(const char *filename, char *genome, int length) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening the file for writing");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "%s\n", genome);
    fclose(file);
}

void read_genome_from_file(const char *filename, char *genome, int max_length) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening the file for reading");
        exit(EXIT_FAILURE);
    }
    fgets(genome, max_length, file);
    fclose(file);
}

void simulate_sequencing(char *genome, char sequences[NUMBER_OF_SEQUENCES][MAX_SEQUENCE_LENGTH], int length) {
    printf("Simulating sequencing...\n");
    for (int i = 0; i < NUMBER_OF_SEQUENCES; ++i) {
        int start = rand() % (length - MAX_SEQUENCE_LENGTH);
        strncpy(sequences[i], &genome[start], MAX_SEQUENCE_LENGTH);
        sequences[i][MAX_SEQUENCE_LENGTH - 1] = '\0'; // Null-terminate
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generator

    char genome[MAX_GENOME_LENGTH + 1]; // +1 for null terminator
    char sequences[NUMBER_OF_SEQUENCES][MAX_SEQUENCE_LENGTH];

    // Generate a random genome sequence
    generate_random_sequence(genome, MAX_GENOME_LENGTH);
    printf("Generated Genome Sequence: %s\n", genome);

    // Write the genome to a file
    write_genome_to_file("genome.txt", genome, MAX_GENOME_LENGTH);
    printf("Genome sequence written to 'genome.txt'\n");

    // Read the genome back from the file
    char genome_from_file[MAX_GENOME_LENGTH + 1];
    read_genome_from_file("genome.txt", genome_from_file, MAX_GENOME_LENGTH);
    printf("Genome read from file: %s\n", genome_from_file);

    // Simulate sequencing
    simulate_sequencing(genome_from_file, sequences, MAX_GENOME_LENGTH);

    return 0;
}