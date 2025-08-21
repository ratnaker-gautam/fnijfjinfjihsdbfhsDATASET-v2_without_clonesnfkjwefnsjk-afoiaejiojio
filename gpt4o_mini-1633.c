//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define NUM_SEQUENCES 10

typedef struct {
    char id[20];
    char sequence[MAX_GENOME_LENGTH];
} GenomeSequence;

void generate_random_sequence(char *seq, int length) {
    const char *bases = "ACGT";
    for (int i = 0; i < length; ++i) {
        seq[i] = bases[rand() % 4];
    }
    seq[length] = '\0'; // Null-terminate the string
}

void print_genome_sequence(const GenomeSequence *genome) {
    printf("ID: %s\n", genome->id);
    printf("Sequence: %s\n", genome->sequence);
}

void write_sequences_to_file(const GenomeSequence *sequences, int count) {
    FILE *file = fopen("genome_sequences.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, ">%s\n%s\n", sequences[i].id, sequences[i].sequence);
    }
    fclose(file);
    printf("Genome sequences written to genome_sequences.txt\n");
}

void make_homologous_sequences(GenomeSequence *sequences) {
    srand(time(NULL));
    for (int i = 0; i < NUM_SEQUENCES; ++i) {
        snprintf(sequences[i].id, sizeof(sequences[i].id), "Seq_%d", i + 1);
        generate_random_sequence(sequences[i].sequence, 100 + rand() % 901); // Length between 100 and 1000
    }
}

void perform_mutation(GenomeSequence *seq) {
    for (int i = 0; i < rand() % 10; ++i) { // Random number of mutations
        int pos = rand() % strlen(seq->sequence);
        const char *bases = "ACGT";
        seq->sequence[pos] = bases[rand() % 4]; // Random mutation
    }
}

void simulate_sequencing(GenomeSequence *sequences) {
    for (int i = 0; i < NUM_SEQUENCES; ++i) {
        GenomeSequence mutated = sequences[i];
        perform_mutation(&mutated);
        printf("Mutated Sequence (%s):\n", mutated.id);
        print_genome_sequence(&mutated);
    }
}

int main() {
    GenomeSequence sequences[NUM_SEQUENCES];

    make_homologous_sequences(sequences);
    printf("Generated Genome Sequences:\n");
    for (int i = 0; i < NUM_SEQUENCES; ++i) {
        print_genome_sequence(&sequences[i]);
    }

    write_sequences_to_file(sequences, NUM_SEQUENCES);
    
    printf("\nSimulating sequencing process:\n");
    simulate_sequencing(sequences);
    
    return 0;
}