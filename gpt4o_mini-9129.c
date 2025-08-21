//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10
#define BASES "ACGT"

// Function to generate a random DNA sequence
void generate_random_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        int random_index = rand() % 4; // Generate random index for the bases
        sequence[i] = BASES[random_index];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to calculate GC content of a DNA sequence
double calculate_gc_content(const char* sequence) {
    int gc_count = 0;
    for (int i = 0; i < strlen(sequence); i++) {
        if (sequence[i] == 'G' || sequence[i] == 'C') {
            gc_count++;
        }
    }
    return (double)gc_count / strlen(sequence) * 100; // Return GC content in percentage
}

// Function to transcribe DNA to RNA
void transcribe_to_rna(const char* dna, char* rna) {
    for (int i = 0; i < strlen(dna); i++) {
        rna[i] = (dna[i] == 'T') ? 'U' : dna[i]; // Replace T with U
    }
    rna[strlen(dna)] = '\0'; // Null-terminate the string
}

// Function to reverse complement a DNA sequence
void reverse_complement(const char* dna, char* rev_comp) {
    int length = strlen(dna);
    for (int i = 0; i < length; i++) {
        switch (dna[length - 1 - i]) {
            case 'A': rev_comp[i] = 'T'; break;
            case 'T': rev_comp[i] = 'A'; break;
            case 'C': rev_comp[i] = 'G'; break;
            case 'G': rev_comp[i] = 'C'; break;
        }
    }
    rev_comp[length] = '\0'; // Null-terminate the string
}

// Function to print the sequence information
void print_sequence_info(const char* sequence, int index) {
    char rna[SEQUENCE_LENGTH + 1];
    char rev_comp[SEQUENCE_LENGTH + 1];

    transcribe_to_rna(sequence, rna);
    reverse_complement(sequence, rev_comp);
    double gc_content = calculate_gc_content(sequence);

    printf("Sequence %d:\n", index + 1);
    printf("  DNA: %s\n", sequence);
    printf("  RNA: %s\n", rna);
    printf("  Reverse complement: %s\n", rev_comp);
    printf("  GC Content: %.2f%%\n\n", gc_content);
}

int main() {
    srand(time(NULL));

    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]; // 2D array to hold DNA sequences

    // Generate random DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_sequence(sequences[i], SEQUENCE_LENGTH);
    }

    // Print information for each sequence
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        print_sequence_info(sequences[i], i);
    }

    return 0;
}