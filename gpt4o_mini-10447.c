//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 10
#define MAX_MUTATIONS 5
#define BASES "ACGT"

// Function to generate a random DNA sequence
void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        int index = rand() % 4;
        sequence[i] = BASES[index];
    }
    sequence[length] = '\0';
}

// Function to mutate a sequence
void mutate_sequence(char *sequence, int mutations) {
    int length = strlen(sequence);
    for (int i = 0; i < mutations; i++) {
        int pos = rand() % length;
        char original_base = sequence[pos];
        
        char new_base;
        do {
            int index = rand() % 4;
            new_base = BASES[index];
        } while (new_base == original_base);

        sequence[pos] = new_base; // Apply the mutation
    }
}

// Function to print a sequence and its mutations
void print_sequence_with_mutations(const char *original, const char *mutated) {
    printf("Original Sequence: %s\n", original);
    printf("Mutated Sequence:  %s\n", mutated);
    printf("\n");
}

// Function to write sequences to a file
void write_sequences_to_file(const char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH], const char* filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        fprintf(file, "%s\n", sequences[i]);
    }
    fclose(file);
}

// Function to read sequences from a file
void read_sequences_from_file(char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH], const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        if (fgets(sequences[i], MAX_SEQUENCE_LENGTH, file) != NULL) {
            sequences[i][strcspn(sequences[i], "\n")] = 0; // remove newline
        }
    }
    fclose(file);
}

int main() {
    srand(time(NULL)); // Seed random number generator

    char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH];
    char mutated_sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH];

    // Generate random sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_sequence(sequences[i], rand() % (MAX_SEQUENCE_LENGTH - 1) + 1);
    }

    // Generate mutated sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        strcpy(mutated_sequences[i], sequences[i]);
        int mutations = rand() % MAX_MUTATIONS; // Random number of mutations
        mutate_sequence(mutated_sequences[i], mutations);
        print_sequence_with_mutations(sequences[i], mutated_sequences[i]);
    }

    // Write sequences to a file
    write_sequences_to_file(sequences, "sequences.txt");

    // Read sequences back from the file
    char sequences_from_file[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH];
    read_sequences_from_file(sequences_from_file, "sequences.txt");

    printf("Sequences read from file:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("%s\n", sequences_from_file[i]);
    }

    return 0;
}