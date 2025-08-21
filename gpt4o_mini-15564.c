//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQ_LENGTH 1000
#define NUM_SEQUENCES 10
#define BASES "ACGT"

// Function to generate a random DNA sequence
void generate_random_sequence(char *seq, int length) {
    for (int i = 0; i < length; i++) {
        seq[i] = BASES[rand() % 4];  // Choose a base randomly
    }
    seq[length] = '\0';  // Null-terminate the sequence
}

// Function to calculate the GC content of a DNA sequence
float calculate_gc_content(const char *seq) {
    int gc_count = 0;
    for (int i = 0; i < strlen(seq); i++) {
        if (seq[i] == 'G' || seq[i] == 'C') {
            gc_count++;
        }
    }
    return (float)gc_count / strlen(seq) * 100;  // Return GC content as percentage
}

// Function to save sequences to a file
void save_sequences_to_file(const char sequences[NUM_SEQUENCES][MAX_SEQ_LENGTH], const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Unable to open file for writing");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        fprintf(file, ">Sequence %d\n%s\n", i + 1, sequences[i]);
    }
    fclose(file);
}

// Function to print sequences and their GC content
void print_sequences_with_gc_content(const char sequences[NUM_SEQUENCES][MAX_SEQ_LENGTH]) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        float gc_content = calculate_gc_content(sequences[i]);
        printf("Sequence %d: %s\nGC Content: %.2f%%\n\n", i + 1, sequences[i], gc_content);
    }
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    char sequences[NUM_SEQUENCES][MAX_SEQ_LENGTH];

    // Generate random DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int length = rand() % (MAX_SEQ_LENGTH - 1) + 1;  // Random length between 1 and MAX_SEQ_LENGTH
        generate_random_sequence(sequences[i], length);
    }

    // Print the sequences and their GC content
    print_sequences_with_gc_content(sequences);

    // Save sequences to a file
    save_sequences_to_file(sequences, "sequences.txt");

    return 0;
}