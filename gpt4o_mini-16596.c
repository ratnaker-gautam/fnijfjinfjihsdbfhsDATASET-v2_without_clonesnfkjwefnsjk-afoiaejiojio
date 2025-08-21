//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define NUMBER_OF_SEQUENCES 10
#define BASES "ACGT"

// Function to generate a random base character
char random_base() {
    return BASES[rand() % 4];
}

// Function to generate a random DNA sequence
void generate_dna_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = random_base();
    }
    sequence[length] = '\0'; // Null terminate the string
}

// Function to strip non-DNA characters from the sequence
void clean_sequence(char *sequence) {
    char cleaned[MAX_SEQUENCE_LENGTH];
    int j = 0;

    for (int i = 0; sequence[i] != '\0'; i++) {
        if (strchr(BASES, sequence[i]) != NULL) {
            cleaned[j++] = sequence[i];
        }
    }
    cleaned[j] = '\0';

    // Copy cleaned sequence back to original
    strcpy(sequence, cleaned);
}

// Function to simulate a sequencing error
void introduce_sequencing_error(char *sequence) {
    int length = strlen(sequence);
    if (length > 0) {
        int error_position = rand() % length;
        sequence[error_position] = random_base(); // Introduce an error
    }
}

// Function to print the sequence and its length
void print_sequence(const char *label, const char *sequence) {
    printf("%s: %s | Length: %zu\n", label, sequence, strlen(sequence));
}

// Function to save sequences to a file
void save_sequences_to_file(const char *filename, char sequences[NUMBER_OF_SEQUENCES][MAX_SEQUENCE_LENGTH]) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    for (int i = 0; i < NUMBER_OF_SEQUENCES; i++) {
        fprintf(file, "%s\n", sequences[i]);
    }

    fclose(file);
    printf("Sequences saved to %s\n", filename);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char sequences[NUMBER_OF_SEQUENCES][MAX_SEQUENCE_LENGTH];
    char cleaned_sequences[NUMBER_OF_SEQUENCES][MAX_SEQUENCE_LENGTH];

    // Generate random DNA sequences
    for (int i = 0; i < NUMBER_OF_SEQUENCES; i++) {
        generate_dna_sequence(sequences[i], rand() % (MAX_SEQUENCE_LENGTH - 1) + 1); // Length between 1 and MAX
        print_sequence("Original Sequence", sequences[i]);

        // Clean the sequence
        strcpy(cleaned_sequences[i], sequences[i]);
        clean_sequence(cleaned_sequences[i]);
        print_sequence("Cleaned Sequence", cleaned_sequences[i]);

        // Introduce a sequencing error
        introduce_sequencing_error(cleaned_sequences[i]);
        print_sequence("Sequence with Error", cleaned_sequences[i]);
    }

    // Save sequences to a file
    save_sequences_to_file("dna_sequences.txt", cleaned_sequences);

    return 0;
}