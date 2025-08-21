//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SEQUENCE_LENGTH 100 // Length of generated DNA sequence
#define NUM_SEQUENCES 10    // Number of sequences to generate

// Function prototypes
void generate_dna_sequence(char *sequence, int length);
void print_sequence(const char *sequence);
void simulate_sequencing(const char *sequence);

int main() {
    printf("🎉 Welcome to the Genome Sequencing Simulator! 🎉\n");
    printf("Let's generate some beautiful DNA sequences!\n");

    srand(time(NULL));  // Seed for random number generation

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        char dna_sequence[SEQUENCE_LENGTH + 1]; // +1 for null terminator
        generate_dna_sequence(dna_sequence, SEQUENCE_LENGTH);
        
        printf("\n✨ DNA Sequence %d: ", i + 1);
        print_sequence(dna_sequence);
        
        printf("🔬 Simulating sequencing...\n");
        simulate_sequencing(dna_sequence);
    }

    printf("\n🎊 Thanks for using the Genome Sequencing Simulator! 🎊\n");
    return 0;
}

void generate_dna_sequence(char *sequence, int length) {
    const char bases[] = "ACGT"; // A, C, G, T represent the bases in DNA
    for (int i = 0; i < length; i++) {
        sequence[i] = bases[rand() % 4]; // Randomly select a base
    }
    sequence[length] = '\0'; // Null terminate the string
}

void print_sequence(const char *sequence) {
    printf("%s\n", sequence); // Print the generated DNA sequence
}

void simulate_sequencing(const char *sequence) {
    printf("🔍 Analyzing...\n");
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        printf("Base %03d: %c\n", i + 1, sequence[i]); // Print each base one by one
        // Simulating the delay for analysis
        for (volatile long j = 0; j < 100000000; j++); // Fun delay for dramatic effect
    }

    printf("✅ Sequencing complete for this sequence! 🎉\n");
}