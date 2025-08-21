//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 10
#define MUTATION_RATE 0.05 // 5% mutation rate

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int id;
} Genome;

void generate_random_sequence(char *sequence, int length) {
    const char *nucleotides = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // null-terminate the string
}

void mutate_sequence(char *sequence, float mutation_rate) {
    for (int i = 0; i < strlen(sequence); i++) {
        if ((float)rand() / RAND_MAX < mutation_rate) {
            const char *nucleotides = "ACGT";
            char original_nucleotide = sequence[i];
            sequence[i] = nucleotides[rand() % 4];
            // Ensure the nucleotide changes
            while (sequence[i] == original_nucleotide) {
                sequence[i] = nucleotides[rand() % 4];
            }
        }
    }
}

void print_sequences(Genome *genomes, int count) {
    for (int i = 0; i < count; i++) {
        printf("Genome ID: %d, Sequence: %s\n", genomes[i].id, genomes[i].sequence);
    }
}

void save_sequences_to_file(Genome *genomes, int count) {
    FILE *file = fopen("genomes.txt", "w");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "Genome ID: %d, Sequence: %s\n", genomes[i].id, genomes[i].sequence);
    }
    fclose(file);
}

int main() {
    srand(time(NULL));
    Genome genomes[NUM_SEQUENCES];

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        genomes[i].id = i + 1;
        generate_random_sequence(genomes[i].sequence, MAX_SEQUENCE_LENGTH - 1);
    }

    printf("Original Sequences:\n");
    print_sequences(genomes, NUM_SEQUENCES);

    // Simulate mutation
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        mutate_sequence(genomes[i].sequence, MUTATION_RATE);
    }

    printf("\nMutated Sequences:\n");
    print_sequences(genomes, NUM_SEQUENCES);

    save_sequences_to_file(genomes, NUM_SEQUENCES);
    printf("\nGenomes saved to genomes.txt\n");

    return 0;
}