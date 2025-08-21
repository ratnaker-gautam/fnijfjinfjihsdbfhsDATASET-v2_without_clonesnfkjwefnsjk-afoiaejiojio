//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define SEQUENCE_SIZE 10
#define NUM_GENERATIONS 10

char nucleotide[] = {'A', 'C', 'G', 'T'};

char random_nucleotide() {
    return nucleotide[rand() % 4];
}

void generate_random_genome(char *genome, int length) {
    for (int i = 0; i < length; i++) {
        genome[i] = random_nucleotide();
    }
    genome[length] = '\0'; // Null-terminate the string
}

void mutate_genome(char *genome, int mutations) {
    int length = strlen(genome);
    for (int i = 0; i < mutations; i++) {
        int index = rand() % length;
        genome[index] = random_nucleotide();
    }
}

double compute_similarity(char *genome1, char *genome2) {
    int matches = 0;
    int len1 = strlen(genome1);
    int len2 = strlen(genome2);
    int length = len1 < len2 ? len1 : len2;

    for (int i = 0; i < length; i++) {
        if (genome1[i] == genome2[i]) {
            matches++;
        }
    }

    return (double)matches / length; // Return similarity as a fraction
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    char original_genome[MAX_GENOME_LENGTH + 1];
    char mutated_genome[MAX_GENOME_LENGTH + 1];

    // Generate an original genome
    generate_random_genome(original_genome, MAX_GENOME_LENGTH);
    printf("Original Genome: %s\n", original_genome);

    // Simulate mutations
    for (int gen = 0; gen < NUM_GENERATIONS; gen++) {
        strcpy(mutated_genome, original_genome);
        
        int mutations = rand() % (SEQUENCE_SIZE + 1);
        mutate_genome(mutated_genome, mutations);

        double similarity = compute_similarity(original_genome, mutated_genome);
        printf("Generation %d, Mutations: %d, Similarity: %.2f\n", gen + 1, mutations, similarity);
    }

    return 0;
}