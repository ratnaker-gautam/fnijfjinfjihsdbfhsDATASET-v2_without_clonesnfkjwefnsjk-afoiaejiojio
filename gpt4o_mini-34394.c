//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define SEQUENCE_COUNT 5

typedef struct {
    char sequence[MAX_GENOME_LENGTH];
    int length;
} Genome;

void generate_random_sequence(char *seq, int length) {
    const char bases[] = "ACGT";
    for (int i = 0; i < length; ++i) {
        seq[i] = bases[rand() % 4];
    }
    seq[length] = '\0';  // Null-terminate the string
}

void print_genome(const Genome *genome) {
    printf("Genome Sequence (%d): %s\n", genome->length, genome->sequence);
}

void mutate_genome(Genome *genome, int mutation_rate) {
    for (int i = 0; i < genome->length; ++i) {
        if (rand() % 100 < mutation_rate) {
            const char bases[] = "ACGT";
            genome->sequence[i] = bases[rand() % 4];  // Randomly switch one base
        }
    }
}

void simulate_sequencing(const Genome *genome) {
    printf("Simulating sequencing of genome...\n");
    for (int i = 0; i < genome->length; i += 10) {  // Read in chunks
        char read[11];
        strncpy(read, genome->sequence + i, 10);
        read[10] = '\0';  // Null-terminate the substring
        printf("Read: %s\n", read);
    }
}

void analyze_reads(Genome *genome) {
    int A_count = 0, C_count = 0, G_count = 0, T_count = 0;
    for (int i = 0; i < genome->length; ++i) {
        switch (genome->sequence[i]) {
            case 'A': A_count++; break;
            case 'C': C_count++; break;
            case 'G': G_count++; break;
            case 'T': T_count++; break;
        }
    }
    printf("Base Composition:\nA: %d, C: %d, G: %d, T: %d\n", A_count, C_count, G_count, T_count);
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    Genome genomes[SEQUENCE_COUNT];

    // Generate genomes
    for (int i = 0; i < SEQUENCE_COUNT; ++i) {
        genomes[i].length = rand() % (MAX_GENOME_LENGTH - 1) + 1;  // Length between 1 and MAX_GENOME_LENGTH
        generate_random_sequence(genomes[i].sequence, genomes[i].length);
        print_genome(&genomes[i]);
    }

    // Mutate and simulate sequencing for each genome
    for (int i = 0; i < SEQUENCE_COUNT; ++i) {
        int mutation_rate = rand() % 50;  // Mutation rate between 0 and 49%
        printf("\nMutating genome %d with a mutation rate of %d%%...\n", i + 1, mutation_rate);
        mutate_genome(&genomes[i], mutation_rate);
        print_genome(&genomes[i]);
        simulate_sequencing(&genomes[i]);
        analyze_reads(&genomes[i]);
    }

    return 0;
}