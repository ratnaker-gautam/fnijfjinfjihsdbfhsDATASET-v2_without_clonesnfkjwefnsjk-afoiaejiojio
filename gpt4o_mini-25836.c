//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define SEQUENCE_COUNT 5

// Function to generate a random base
char generate_base() {
    int rand_num = rand() % 4;
    switch(rand_num) {
        case 0: return 'A';
        case 1: return 'T';
        case 2: return 'C';
        case 3: return 'G';
        default: return 'N'; // Safety fallback
    }
}

// Function to generate a random genome sequence
void generate_genome(char *genome, int length) {
    if (length == 0) {
        genome[length] = '\0'; // Null-terminate the string
        return;
    }
    genome[length - 1] = generate_base();
    generate_genome(genome, length - 1);
}

// Function to simulate sequencing a genome
void simulate_sequencing(char *genome, int length) {
    printf("Sequencing Genome: %s\n", genome);
    // Simulated sequencing logic (Just a placeholder for the example)
    for (int i = 0; i < length; i++) {
        printf("Sequencing base %d: %c\n", i + 1, genome[i]);
    }
}

// Function to simulate a population of genomes
void simulate_population(int num_sequences) {
    char genome[MAX_GENOME_LENGTH];
    for (int i = 0; i < num_sequences; i++) {
        int length = rand() % (MAX_GENOME_LENGTH - 1) + 1; // Random length
        generate_genome(genome, length);
        simulate_sequencing(genome, length);
    }
}

// Function to recursively print the genome in reverse order
void print_reverse(char *genome, int index) {
    if (index < 0) {
        return; // Base case
    }
    printf("%c", genome[index]);
    print_reverse(genome, index - 1);
}

// Function to find a base in the genome
int find_base(char *genome, char base, int index, int length) {
    if (index >= length) {
        return -1; // Base not found
    }
    if (genome[index] == base) {
        return index; // Base found
    }
    return find_base(genome, base, index + 1, length);
}

int main() {
    srand(time(NULL)); // Seed for random generation

    // Simulating a population of genomes
    printf("Simulating Population of Genomes\n");
    simulate_population(SEQUENCE_COUNT);
    
    // Example of reverse printing a sample genome
    char sample_genome[] = "ATCGAGTCTAGC";
    int length = strlen(sample_genome);
    printf("\nReverse of Sample Genome: ");
    print_reverse(sample_genome, length - 1);
    printf("\n");

    // Example of finding a base in a sample genome
    char base_to_find = 'G';
    int position = find_base(sample_genome, base_to_find, 0, length);
    if (position != -1) {
        printf("Base '%c' found at position %d\n", base_to_find, position);
    } else {
        printf("Base '%c' not found in the genome\n", base_to_find);
    }

    return 0;
}