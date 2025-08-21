//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1000
#define NUM_SEQUENCES 10
#define MUTATION_RATE 0.05

typedef struct {
    char sequence[MAX_LENGTH];
} DNASequence;

void generate_random_sequence(DNASequence *dna) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < MAX_LENGTH - 1; i++) {
        dna->sequence[i] = nucleotides[rand() % 4];
    }
    dna->sequence[MAX_LENGTH - 1] = '\0';
}

void mutate_sequence(DNASequence *dna) {
    for (int i = 0; i < MAX_LENGTH - 1; i++) {
        if (rand() / (float)RAND_MAX < MUTATION_RATE) {
            dna->sequence[i] = "ACGT"[rand() % 4]; // Randomly choose new nucleotide
        }
    }
}

void complement_sequence(const DNASequence *original, DNASequence *complemented) {
    for (int i = 0; i < MAX_LENGTH - 1; i++) {
        switch (original->sequence[i]) {
            case 'A': complemented->sequence[i] = 'T'; break;
            case 'T': complemented->sequence[i] = 'A'; break;
            case 'C': complemented->sequence[i] = 'G'; break;
            case 'G': complemented->sequence[i] = 'C'; break;
            default: complemented->sequence[i] = original->sequence[i]; break;
        }
    }
    complemented->sequence[MAX_LENGTH - 1] = '\0';
}

void display_sequence(const DNASequence *dna) {
    printf("%s\n", dna->sequence);
}

void write_sequence_to_file(const DNASequence *dna, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) {
        fprintf(file, "%s\n", dna->sequence);
        fclose(file);
    } else {
        perror("Unable to open file for writing");
    }
}

void read_sequence_from_file(DNASequence *dna, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        fgets(dna->sequence, MAX_LENGTH, file);
        fclose(file);
    } else {
        perror("Unable to open file for reading");
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    DNASequence dna[NUM_SEQUENCES];
    DNASequence complemented_dna[NUM_SEQUENCES];

    // Generate random sequences
    printf("Generated DNA Sequences:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_sequence(&dna[i]);
        display_sequence(&dna[i]);
    }

    // Mutate and complement each sequence
    printf("\nMutated and Complemented DNA Sequences:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        mutate_sequence(&dna[i]);
        complement_sequence(&dna[i], &complemented_dna[i]);
        printf("Original: ");
        display_sequence(&dna[i]);
        printf("Complement: ");
        display_sequence(&complemented_dna[i]);
    }

    // Write sequences to file
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        char filename[20];
        snprintf(filename, sizeof(filename), "sequence_%d.txt", i);
        write_sequence_to_file(&dna[i], filename);
    }

    // Read sequences from a file
    printf("\nReading sequences from file sequence_0.txt:\n");
    DNASequence file_sequence;
    read_sequence_from_file(&file_sequence, "sequence_0.txt");
    display_sequence(&file_sequence);

    return 0;
}