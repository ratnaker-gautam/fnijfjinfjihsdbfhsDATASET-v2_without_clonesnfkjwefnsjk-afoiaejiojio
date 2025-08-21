//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQ_LENGTH 1000

// Function to generate a random genome sequence
void generate_sequence(char *sequence, int length) {
    const char *nucleotides = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate sequencing the genome
void simulate_sequencing(char *sequence, char *reads, int read_length, int num_reads) {
    // Seed the random number generator
    srand(time(NULL));

    for (int i = 0; i < num_reads; i++) {
        // Generate random start position for the read
        int start = rand() % (SEQ_LENGTH - read_length);
        strncpy(&reads[i * (read_length + 1)], &sequence[start], read_length);
        reads[i * (read_length + 1) + read_length] = '\0'; // Null-terminate each read
    }
}

// Function to output the generated sequence and reads to a file
void output_to_file(const char *filename, char *sequence, char *reads, int num_reads, int read_length) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file");
        exit(1);
    }

    fprintf(file, "Generated Genome Sequence:\n%s\n\n", sequence);
    fprintf(file, "Simulated Reads:\n");
    for (int i = 0; i < num_reads; i++) {
        fprintf(file, "%s\n", &reads[i * (read_length + 1)]);
    }

    fclose(file);
}

int main() {
    char genome_sequence[SEQ_LENGTH + 1]; // +1 for null-terminator
    int num_reads = 10; // Number of reads to simulate
    int read_length = 100; // Length of each read

    // Allocate memory for reads
    char *reads = malloc(num_reads * (read_length + 1));
    if (!reads) {
        perror("Error allocating memory for reads");
        return 1;
    }

    // Generate the random genome sequence
    generate_sequence(genome_sequence, SEQ_LENGTH);
    printf("Genome sequence generated successfully.\n");

    // Simulate sequencing
    simulate_sequencing(genome_sequence, reads, read_length, num_reads);
    printf("Sequencing simulation completed successfully.\n");

    // Output results to file
    output_to_file("genome_simulation_output.txt", genome_sequence, reads, num_reads, read_length);
    printf("Results saved to genome_simulation_output.txt\n");

    // Clean up
    free(reads);
    
    return 0;
}