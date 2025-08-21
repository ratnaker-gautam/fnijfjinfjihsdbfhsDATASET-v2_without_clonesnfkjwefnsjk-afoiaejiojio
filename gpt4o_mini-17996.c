//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 10000
#define NUM_NUCLEOTIDES 4 // A, C, G, T

typedef struct {
    char *genome;
    size_t length;
} Genome;

Genome* create_genome(size_t length) {
    Genome *new_genome = (Genome*)malloc(sizeof(Genome));
    if (!new_genome) {
        perror("Failed to allocate memory for genome");
        exit(EXIT_FAILURE);
    }

    new_genome->genome = (char*)malloc(length + 1);
    if (!new_genome->genome) {
        perror("Failed to allocate memory for genome sequence");
        free(new_genome);
        exit(EXIT_FAILURE);
    }
    new_genome->length = length;
    new_genome->genome[length] = '\0'; // Null-terminate the string

    return new_genome;
}

void free_genome(Genome *genome) {
    free(genome->genome);
    free(genome);
}

void generate_random_genome(Genome *genome) {
    const char nucleotides[NUM_NUCLEOTIDES] = {'A', 'C', 'G', 'T'};
    srand(time(NULL));

    for (size_t i = 0; i < genome->length; i++) {
        genome->genome[i] = nucleotides[rand() % NUM_NUCLEOTIDES];
    }
}

void mutate_genome(Genome *genome, size_t num_mutations) {
    const char nucleotides[NUM_NUCLEOTIDES] = {'A', 'C', 'G', 'T'};
    srand(time(NULL));

    for (size_t i = 0; i < num_mutations; i++) {
        size_t position = rand() % genome->length;
        genome->genome[position] = nucleotides[rand() % NUM_NUCLEOTIDES];
    }
}

void save_genome_to_file(const Genome *genome, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not open file for writing");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "%s\n", genome->genome);
    fclose(file);
}

Genome* load_genome_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file for reading");
        exit(EXIT_FAILURE);
    }

    Genome *genome = create_genome(MAX_GENOME_LENGTH);
    fread(genome->genome, sizeof(char), MAX_GENOME_LENGTH, file);
    genome->length = strlen(genome->genome);
    fclose(file);

    return genome;
}

void display_genome(const Genome *genome) {
    printf("Genome Sequence: %s\n", genome->genome);
    printf("Length: %zu\n", genome->length);
}

int main() {
    size_t genome_length = 100; // Defaults for demo
    printf("Creating a genome of length: %zu\n", genome_length);

    Genome *my_genome = create_genome(genome_length);
    generate_random_genome(my_genome);
    
    printf("Generated Genome:\n");
    display_genome(my_genome);

    size_t mutations = 5;
    printf("\nMutating the genome with %zu mutations...\n", mutations);
    mutate_genome(my_genome, mutations);
    
    printf("Mutated Genome:\n");
    display_genome(my_genome);

    const char *filename = "genome.txt";
    printf("\nSaving genome to file: %s\n", filename);
    save_genome_to_file(my_genome, filename);

    printf("\nLoading genome from file:\n");
    Genome *loaded_genome = load_genome_from_file(filename);
    display_genome(loaded_genome);

    free_genome(my_genome);
    free_genome(loaded_genome);

    return 0;
}