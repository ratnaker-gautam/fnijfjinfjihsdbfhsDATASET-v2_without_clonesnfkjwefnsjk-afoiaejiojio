//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 10000
#define MAX_NUM_SEQ 5
#define BASES "ACGT"

// Function to generate a random DNA sequence
void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        int random_index = rand() % 4;
        sequence[i] = BASES[random_index];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate sequencing errors
void introduce_errors(char *sequence, int error_rate) {
    for (int i = 0; i < strlen(sequence); i++) {
        if (rand() % 100 < error_rate) {
            int random_index = rand() % 4;
            sequence[i] = BASES[random_index]; // Introduce a random base
        }
    }
}

// Function to simulate creating a paired-end sequencing dataset
void create_paired_end_sequences(char *sequence, char *seq1, char *seq2, int read_length) {
    int start_pos = rand() % (strlen(sequence) - read_length + 1);
    strncpy(seq1, sequence + start_pos, read_length);
    seq1[read_length] = '\0'; // Null-terminate the first read

    start_pos += read_length; // Take the second read after the first
    strncpy(seq2, sequence + start_pos, read_length);
    seq2[read_length] = '\0'; // Null-terminate the second read
}

// Function to print the sequences
void print_sequences(const char *description, const char *seq1, const char *seq2) {
    printf("%s:\n", description);
    printf("Read 1: %s\n", seq1);
    printf("Read 2: %s\n", seq2);
}

int main() {
    srand(time(NULL)); // Seed random number generator

    char sequence[MAX_SEQUENCE_LENGTH];
    char read1[MAX_SEQUENCE_LENGTH / 2];
    char read2[MAX_SEQUENCE_LENGTH / 2];
    
    int number_of_sequences = MAX_NUM_SEQ;
    int sequence_length = 1000; // Each sequence is 1000 bases long
    int read_length = 250; // Each read is 250 bases long
    int error_rate = 5; // 5% error rate

    printf("Welcome to the C Genome Sequencing Simulator!\n");

    // Generate and simulate sequencing for multiple sequences
    for (int i = 0; i < number_of_sequences; i++) {
        generate_random_sequence(sequence, sequence_length);
        printf("\nGenerated Sequence %d: %s\n", i + 1, sequence);
        
        introduce_errors(sequence, error_rate);
        printf("Sequence %d after introducing errors: %s\n", i + 1, sequence);

        create_paired_end_sequences(sequence, read1, read2, read_length);
        print_sequences("Paired-End Sequencing Reads", read1, read2);
    }

    printf("\nSimulation completed successfully!\n");
    return 0;
}