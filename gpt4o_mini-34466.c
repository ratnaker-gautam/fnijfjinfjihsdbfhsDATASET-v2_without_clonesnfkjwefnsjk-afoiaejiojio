//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define MAX_ERRORS 5
#define ERROR_RATE 0.05

// Function prototypes
void generate_random_dna_sequence(char *sequence, int length);
void simulate_sequencing(const char *input_sequence, char *output_sequence);
void introduce_errors(char *sequence, int length);
void display_sequence(const char *sequence);
void log_sequence_to_file(const char *filename, const char *sequence);

int main() {
    char original_sequence[SEQUENCE_LENGTH + 1];
    char sequenced_output[SEQUENCE_LENGTH + 1];

    srand((unsigned int)time(NULL));

    // Generate a random DNA sequence
    generate_random_dna_sequence(original_sequence, SEQUENCE_LENGTH);
    original_sequence[SEQUENCE_LENGTH] = '\0'; // Null-terminate the string

    printf("Original DNA Sequence: ");
    display_sequence(original_sequence);

    // Simulate sequencing of the DNA
    simulate_sequencing(original_sequence, sequenced_output);
    sequenced_output[SEQUENCE_LENGTH] = '\0'; // Null-terminate the string

    printf("Sequenced Output (with errors): ");
    display_sequence(sequenced_output);

    // Log sequences to a file
    log_sequence_to_file("genome_sequencing_log.txt", original_sequence);
    log_sequence_to_file("genome_sequencing_log.txt", sequenced_output);

    return 0;
}

void generate_random_dna_sequence(char *sequence, int length) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
}

void simulate_sequencing(const char *input_sequence, char *output_sequence) {
    strcpy(output_sequence, input_sequence);  // Copy the original sequence
    introduce_errors(output_sequence, SEQUENCE_LENGTH); // Introduce random errors
}

void introduce_errors(char *sequence, int length) {
    int number_of_errors = (int)(length * ERROR_RATE);
    for (int i = 0; i < number_of_errors; i++) {
        int index = rand() % length;
        char new_nucleotide;

        // Generate a random nucleotide different from the original
        do {
            new_nucleotide = "ACGT"[rand() % 4];
        } while (new_nucleotide == sequence[index]);

        sequence[index] = new_nucleotide; // Introduce an error
    }
}

void display_sequence(const char *sequence) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        putchar(sequence[i]);
        if ((i + 1) % 10 == 0) {
            putchar(' '); // Format output every 10 bases
        }
    }
    putchar('\n'); // Newline after the sequence
}

void log_sequence_to_file(const char *filename, const char *sequence) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    fprintf(file, "%s\n", sequence);
    fclose(file);
}