//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQ_LENGTH 1000
#define NUM_SEQUENCES 10
#define BASES "ACGT"

typedef struct {
    char sequence[MAX_SEQ_LENGTH];
    int length;
} DNASequence;

void generate_random_sequence(DNASequence *seq) {
    seq->length = rand() % (MAX_SEQ_LENGTH - 1) + 1; // Length between 1 and MAX_SEQ_LENGTH
    for (int i = 0; i < seq->length; i++) {
        seq->sequence[i] = BASES[rand() % 4]; // Randomly select A, C, G, or T
    }
    seq->sequence[seq->length] = '\0'; // Null-terminate the string
}

void print_sequence(const DNASequence *seq) {
    printf("Sequence Length: %d\n", seq->length);
    printf("Sequence: %s\n\n", seq->sequence);
}

void create_sequences(DNASequence sequences[], int num_sequences) {
    for (int i = 0; i < num_sequences; i++) {
        generate_random_sequence(&sequences[i]);
    }
}

void save_sequences_to_file(const DNASequence sequences[], int num_sequences, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s for writing.\n", filename);
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < num_sequences; i++) {
        fprintf(file, ">Sequence %d\n", i + 1);
        fprintf(file, "%s\n", sequences[i].sequence);
    }
    fclose(file);
}

void load_sequences_from_file(DNASequence sequences[], int *num_sequences, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s for reading.\n", filename);
        exit(EXIT_FAILURE);
    }
    *num_sequences = 0;
    while (*num_sequences < NUM_SEQUENCES && fscanf(file, ">Sequence %*d\n%[^\n]\n", sequences[*num_sequences].sequence) == 1) {
        sequences[*num_sequences].length = strlen(sequences[*num_sequences].sequence);
        (*num_sequences)++;
    }
    fclose(file);
}

void complement_sequence(const DNASequence *seq, DNASequence *complemented_seq) {
    complemented_seq->length = seq->length;
    for (int i = 0; i < seq->length; i++) {
        char base = seq->sequence[i];
        complemented_seq->sequence[i] = (base == 'A') ? 'T' :
                                         (base == 'T') ? 'A' :
                                         (base == 'C') ? 'G' : 'C';
    }
    complemented_seq->sequence[complemented_seq->length] = '\0'; // Null-terminate
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    DNASequence sequences[NUM_SEQUENCES];
    create_sequences(sequences, NUM_SEQUENCES);
    
    printf("Generated DNA Sequences:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        print_sequence(&sequences[i]);
    }

    const char *filename = "dna_sequences.txt";
    save_sequences_to_file(sequences, NUM_SEQUENCES, filename);
    printf("DNA sequences saved to %s\n", filename);

    int loaded_sequences_count;
    DNASequence loaded_sequences[NUM_SEQUENCES];
    load_sequences_from_file(loaded_sequences, &loaded_sequences_count, filename);
    
    printf("Loaded DNA Sequences from file:\n");
    for (int i = 0; i < loaded_sequences_count; i++) {
        print_sequence(&loaded_sequences[i]);
    }

    printf("Complement of Loaded Sequences:\n");
    for (int i = 0; i < loaded_sequences_count; i++) {
        DNASequence complemented_seq;
        complement_sequence(&loaded_sequences[i], &complemented_seq);
        print_sequence(&complemented_seq);
    }

    return 0;
}