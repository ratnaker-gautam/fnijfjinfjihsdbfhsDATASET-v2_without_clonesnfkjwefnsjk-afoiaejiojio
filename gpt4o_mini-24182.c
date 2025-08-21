//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 10
#define MAX_MUTATIONS 10
#define ALPHABET "ACGT"

void generate_random_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        int random_index = rand() % 4; // There are four letters in DNA: A, C, G, T
        sequence[i] = ALPHABET[random_index];
    }
    sequence[length] = '\0'; // Null terminate the string
}

void introduce_mutations(char* sequence, int num_mutations) {
    int length = strlen(sequence);
    for (int i = 0; i < num_mutations; i++) {
        int mutation_index = rand() % length; // Pick a random position to mutate
        char original_nucleotide = sequence[mutation_index];
        
        // Pick a new nucleotide that's different from the original
        char new_nucleotide;
        do {
            int random_index = rand() % 4;
            new_nucleotide = ALPHABET[random_index];
        } while (new_nucleotide == original_nucleotide);
        
        // Update the sequence
        sequence[mutation_index] = new_nucleotide;
    }
}

void print_sequence(const char* sequence, int index) {
    printf("Sequence %d: %s\n", index, sequence);
}

void save_sequences_to_file(const char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH], const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        fprintf(file, "Sequence %d: %s\n", i + 1, sequences[i]);
    }
    fclose(file);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]; // +1 for the null terminator

    // Generate random sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_sequence(sequences[i], SEQUENCE_LENGTH);
        introduce_mutations(sequences[i], rand() % MAX_MUTATIONS); // Introduce a random number of mutations
    }

    // Print all sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        print_sequence(sequences[i], i + 1);
    }

    // Save sequences to a file
    const char* filename = "generated_sequences.txt";
    save_sequences_to_file(sequences, filename);
    printf("Sequences saved to %s\n", filename);

    // Additionally print statistics
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int mutation_count = 0;
        for (int j = 0; j < SEQUENCE_LENGTH; j++) {
            if (sequences[i][j] != 'A' && sequences[i][j] != 'C' && sequences[i][j] != 'G' && sequences[i][j] != 'T') {
                mutation_count++;
            }
        }
        printf("Sequence %d has %d mutations.\n", i + 1, mutation_count);
    }

    return 0;
}