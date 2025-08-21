//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENES 1000
#define MAX_SEQUENCES 10
#define SEQUENCE_LENGTH 50

typedef struct {
    char name[20];
    char sequence[SEQUENCE_LENGTH + 1]; // Leaving room for null terminator
} Gene;

void generate_random_sequence(char *seq, int length) {
    const char *nucleotides = "ACGT";
    
    for (int i = 0; i < length; i++) {
        seq[i] = nucleotides[rand() % 4];
    }
    seq[length] = '\0'; // Null-terminate the string
}

void print_genes(Gene *genes, int count) {
    for (int i = 0; i < count; i++) {
        printf("Gene: %s\n", genes[i].name);
        printf("Sequence: %s\n\n", genes[i].sequence);
    }
}

void simulate_genome_sequencing(Gene *genes, int *gene_count) {
    *gene_count = rand() % (MAX_GENES - 1) + 1; // Create at least 1 gene
    
    for (int i = 0; i < *gene_count; i++) {
        snprintf(genes[i].name, sizeof(genes[i].name), "Gene_%d", i + 1);
        generate_random_sequence(genes[i].sequence, SEQUENCE_LENGTH);
    }
}

char* mutate_sequence(char *original) {
    char *mutated = strdup(original);
    int mutation_site = rand() % SEQUENCE_LENGTH; // Random site to mutate
    char nucleotides[] = "ACGT";
    
    // Mutate by changing the nucleotide at the mutation site
    char new_nucleotide;
    do {
        new_nucleotide = nucleotides[rand() % 4];
    } while (new_nucleotide == mutated[mutation_site]); // Ensure it's an actual mutation
    
    mutated[mutation_site] = new_nucleotide;
    return mutated;
}

void simulate_mutations(Gene *genes, int count) {
    printf("Simulating mutations...\n\n");
    for (int i = 0; i < count; i++) {
        char *mutated_sequence = mutate_sequence(genes[i].sequence);
        printf("Original: %s -> Mutated: %s\n", genes[i].sequence, mutated_sequence);
        free(mutated_sequence); // Free the mutated sequence
    }
}

int main() {
    srand((unsigned int)time(NULL)); // Seed random number generator
    Gene genes[MAX_GENES];
    int gene_count;

    simulate_genome_sequencing(genes, &gene_count);
    printf("Generated Genes:\n\n");
    print_genes(genes, gene_count);

    simulate_mutations(genes, gene_count);

    return 0;
}