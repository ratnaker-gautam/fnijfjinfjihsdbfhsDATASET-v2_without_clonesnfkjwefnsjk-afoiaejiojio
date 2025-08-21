//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQ_LENGTH 1000
#define NUM_SEQUENCES 10

typedef struct {
    char name[50];
    char sequence[MAX_SEQ_LENGTH];
} GenomeSequence;

char random_nucleotide() {
    int r = rand() % 4;
    switch (r) {
        case 0: return 'A';
        case 1: return 'C';
        case 2: return 'G';
        case 3: return 'T';
        default: return 'N'; // This should never happen
    }
}

void generate_random_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = random_nucleotide();
    }
    sequence[length] = '\0'; // Null terminate the string
}

void print_genome_sequences(GenomeSequence* genomes, int num) {
    for (int i = 0; i < num; i++) {
        printf("Genome %d: %s\n", i + 1, genomes[i].name);
        printf("Sequence: %s\n\n", genomes[i].sequence);
    }
}

void save_genome_sequences_to_file(GenomeSequence* genomes, int num, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }

    for (int i = 0; i < num; i++) {
        fprintf(file, ">%s\n", genomes[i].name);
        fprintf(file, "%s\n", genomes[i].sequence);
    }

    fclose(file);
}

int main() {
    srand(time(NULL));
    GenomeSequence genomes[NUM_SEQUENCES];
    int seq_length = 100; // Length of each sequence

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        sprintf(genomes[i].name, "Genome_%d", i + 1);
        generate_random_sequence(genomes[i].sequence, seq_length);
    }

    printf("Generated Genome Sequences:\n\n");
    print_genome_sequences(genomes, NUM_SEQUENCES);

    const char* filename = "genome_sequences.fasta";
    save_genome_sequences_to_file(genomes, NUM_SEQUENCES, filename);
    printf("Genome sequences saved to %s\n", filename);

    return 0;
}