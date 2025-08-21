//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_SIZE 1000
#define MAX_READ_LENGTH 50
#define NUM_READS 100
#define MIN_QUALITY_SCORE 20
#define BASES "ACGT"

typedef struct {
    char sequence[MAX_READ_LENGTH + 1];
    int quality[MAX_READ_LENGTH];
} Read;

typedef struct {
    char genome[MAX_GENOME_SIZE + 1];
    int size;
} Genome;

void generate_random_genome(Genome *genome, int size) {
    const char *bases = BASES;
    genome->size = size;

    for (int i = 0; i < size; i++) {
        genome->genome[i] = bases[rand() % 4];
    }
    genome->genome[size] = '\0'; // Null-terminate the string
}

void generate_reads(Genome *genome, Read reads[], int num_reads, int read_length) {
    for (int i = 0; i < num_reads; i++) {
        int start_position = rand() % (genome->size - read_length);
        strncpy(reads[i].sequence, genome->genome + start_position, read_length);
        reads[i].sequence[read_length] = '\0'; // Null-terminate the read

        // Generate quality scores
        for (int j = 0; j < read_length; j++) {
            reads[i].quality[j] = MIN_QUALITY_SCORE + rand() % (41 - MIN_QUALITY_SCORE);
        }
    }
}

void simulate_sequencing(Genome *genome, Read reads[], int num_reads, int read_length) {
    printf("Simulated Sequencing Reads:\n");
    for (int i = 0; i < num_reads; i++) {
        printf("Read %d: %s | Quality Scores: ", i + 1, reads[i].sequence);
        for (int j = 0; j < read_length; j++) {
            printf("%d ", reads[i].quality[j]);
        }
        printf("\n");
    }
}

void save_genome_to_file(Genome *genome, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for writing\n", filename);
        exit(1);
    }
    fprintf(file, "%s\n", genome->genome);
    fclose(file);
}

void load_genome_from_file(Genome *genome, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading\n", filename);
        exit(1);
    }
    fgets(genome->genome, MAX_GENOME_SIZE, file);
    genome->size = strlen(genome->genome) - 1; // Exclude newline character
    genome->genome[genome->size] = '\0'; // Null-terminate
    fclose(file);
}

void print_genome(const Genome *genome) {
    printf("Genome Sequence:\n%s\n", genome->genome);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Genome genome;
    generate_random_genome(&genome, MAX_GENOME_SIZE);

    // Save to file
    save_genome_to_file(&genome, "genome.txt");
    printf("Generated genome saved to genome.txt\n");

    // Load from file and print
    Genome loaded_genome;
    load_genome_from_file(&loaded_genome, "genome.txt");
    print_genome(&loaded_genome);

    Read reads[NUM_READS];
    generate_reads(&loaded_genome, reads, NUM_READS, MAX_READ_LENGTH);
    simulate_sequencing(&loaded_genome, reads, NUM_READS, MAX_READ_LENGTH);

    return 0;
}