//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define NUM_SEQUENCES 5

const char *nucleotides = "ACGT";

typedef struct {
    char sequence[MAX_GENOME_LENGTH];
    int length;
} Genome;

Genome generate_random_genome(int length) {
    Genome new_genome;
    new_genome.length = length;

    for (int i = 0; i < length; i++) {
        new_genome.sequence[i] = nucleotides[rand() % 4];
    }
    new_genome.sequence[length] = '\0';
    
    return new_genome;
}

void print_genome(const Genome genome) {
    printf("Genome Length: %d\n", genome.length);
    printf("Sequence: %s\n\n", genome.sequence);
}

void save_to_file(const Genome *genomes, int num_genomes) {
    FILE *file = fopen("genomes.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file for writing.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < num_genomes; i++) {
        fprintf(file, "Genome %d:\n", i + 1);
        fprintf(file, "Length: %d\n", genomes[i].length);
        fprintf(file, "Sequence: %s\n\n", genomes[i].sequence);
    }
    
    fclose(file);
    printf("Genomes successfully saved to genomes.txt\n");
}

void mutate_genome(Genome *genome) {
    for (int i = 0; i < genome->length; i++) {
        if (rand() % 10 < 3) { // 30% chance to mutate
            genome->sequence[i] = nucleotides[rand() % 4];
        }
    }
}

void compare_genomes(const Genome *g1, const Genome *g2) {
    int differences = 0;
    int min_length = (g1->length < g2->length) ? g1->length : g2->length;

    for (int i = 0; i < min_length; i++) {
        if (g1->sequence[i] != g2->sequence[i]) {
            differences++;
        }
    }
    differences += abs(g1->length - g2->length); // Account for length difference
    
    printf("Number of differences between genomes: %d\n\n", differences);
}

int main() {
    srand(time(NULL));
    Genome genomes[NUM_SEQUENCES];

    printf("Generating random genomes...\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int length = rand() % MAX_GENOME_LENGTH + 1; // Length between 1 and MAX_GENOME_LENGTH
        genomes[i] = generate_random_genome(length);
        print_genome(genomes[i]);
    }

    save_to_file(genomes, NUM_SEQUENCES);

    printf("Mutating genomes...\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        mutate_genome(&genomes[i]);
        printf("After mutation:\n");
        print_genome(genomes[i]);
    }

    printf("Comparing genomes...\n");
    for (int i = 0; i < NUM_SEQUENCES - 1; i++) {
        compare_genomes(&genomes[i], &genomes[i + 1]);
    }

    return 0;
}