//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQ_LENGTH 100
#define NUM_SEQUENCES 10

typedef struct {
    char sequence[MAX_SEQ_LENGTH + 1];
} GenomeSequence;

void generate_random_sequence(char* seq, int length) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < length; i++) {
        seq[i] = nucleotides[rand() % 4];
    }
    seq[length] = '\0'; // Null-terminate the string
}

void print_sequences(GenomeSequence* genomes, int count) {
    printf("Generated Genome Sequences:\n");
    for (int i = 0; i < count; i++) {
        printf("Sequence %d: %s\n", i + 1, genomes[i].sequence);
    }
    printf("\n");
}

void calculate_gc_content(GenomeSequence* genomes, int count) {
    printf("GC Content:\n");
    for (int i = 0; i < count; i++) {
        int gc_count = 0;
        for (int j = 0; j < strlen(genomes[i].sequence); j++) {
            if (genomes[i].sequence[j] == 'G' || genomes[i].sequence[j] == 'C') {
                gc_count++;
            }
        }
        float gc_content = (float)gc_count / strlen(genomes[i].sequence) * 100;
        printf("Sequence %d GC Content: %.2f%%\n", i + 1, gc_content);
    }
    printf("\n");
}

void save_sequences_to_file(GenomeSequence* genomes, int count, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, ">Sequence_%d\n%s\n", i + 1, genomes[i].sequence);
    }
    fclose(file);
    printf("Sequences saved to %s\n", filename);
}

void mutate_sequence(char* seq, float mutation_rate) {
    for (int i = 0; i < strlen(seq); i++) {
        if ((float)rand() / RAND_MAX < mutation_rate) {
            seq[i] = "ACGT"[rand() % 4];
        }
    }
}

int main() {
    srand(time(NULL));

    GenomeSequence genomes[NUM_SEQUENCES];

    // Generate random genome sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_sequence(genomes[i].sequence, MAX_SEQ_LENGTH);
    }

    print_sequences(genomes, NUM_SEQUENCES);
    calculate_gc_content(genomes, NUM_SEQUENCES);
    
    const char* output_filename = "genomes.txt";
    save_sequences_to_file(genomes, NUM_SEQUENCES, output_filename);

    // Mutate sequences
    float mutation_rate = 0.05;
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        mutate_sequence(genomes[i].sequence, mutation_rate);
    }

    print_sequences(genomes, NUM_SEQUENCES);
    calculate_gc_content(genomes, NUM_SEQUENCES);

    return 0;
}