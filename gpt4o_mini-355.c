//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_SIZE 10000
#define ENTRY_LENGTH 50
#define MUTATION_RATE 0.01

// This function generates a random nucleotide
char generate_random_nucleotide() {
    int rand_num = rand() % 4;
    switch (rand_num) {
        case 0: return 'A';
        case 1: return 'C';
        case 2: return 'G';
        case 3: return 'T';
        default: return 'N'; // Should never reach here
    }
}

// This function creates a random genome sequence of a specified size
void generate_random_genome(char *genome, size_t size) {
    for (size_t i = 0; i < size; i++) {
        genome[i] = generate_random_nucleotide();
    }
    genome[size] = '\0'; // Null terminate the string
}

// This function simulates a mutation in the genome based on the mutation rate
void mutate_genome(char *genome, size_t size) {
    for (size_t i = 0; i < size; i++) {
        if ((double)rand() / (double)RAND_MAX < MUTATION_RATE) {
            genome[i] = generate_random_nucleotide();
        }
    }
}

// This function prints the genome in a more readable format
void print_genome(const char *genome) {
    for (size_t i = 0; i < strlen(genome); i++) {
        putchar(genome[i]);
        if ((i + 1) % ENTRY_LENGTH == 0) {
            putchar('\n');
        }
    }
    if (strlen(genome) % ENTRY_LENGTH != 0) {
        putchar('\n');
    }
}

// This function saves the genome to a file
void save_genome_to_file(const char *genome, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) {
        fprintf(file, "%s\n", genome);
        fclose(file);
        printf("Genome saved to %s\n", filename);
    } else {
        perror("Error saving genome to file");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char genome[MAX_GENOME_SIZE];
    generate_random_genome(genome, MAX_GENOME_SIZE - 1);

    printf("Original Genome:\n");
    print_genome(genome);

    // Mutate the genome
    mutate_genome(genome, strlen(genome));
    
    printf("\nMutated Genome:\n");
    print_genome(genome);

    // Save genome to a file
    save_genome_to_file(genome, "genome.txt");

    return 0;
}