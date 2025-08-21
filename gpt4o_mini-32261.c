//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 5

// Function to generate a random DNA sequence
void generate_dna_sequence(char* sequence, int length) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate romantic interactions
void romantic_interaction(char* dna_1, char* dna_2) {
    printf("In the dance of love, two DNA strands intertwine...\n");
    printf("Sequence 1: %s\n", dna_1);
    printf("Sequence 2: %s\n", dna_2);
    
    int match_count = 0;
    for (int i = 0; i < MAX_SEQUENCE_LENGTH; i++) {
        if (dna_1[i] == dna_2[i]) {
            match_count++;
        }
    }
    
    float similarity = (float)match_count / MAX_SEQUENCE_LENGTH * 100;
    printf("Their romantic compatibility is %.2f%%.\n\n", similarity);
}

// The main function
int main() {
    // Seed for random number generation
    srand(time(NULL));

    // Array to hold DNA sequences
    char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH + 1];

    // Generate romantic DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Creating a unique DNA sequence for a soul mate...\n");
        generate_dna_sequence(sequences[i], MAX_SEQUENCE_LENGTH - 1); // -1 to leave space for the null terminator
        printf("Your sequence: %s\n", sequences[i]);
        printf("Fate has intertwined your chances of love...\n\n");
    }

    // Simulate a romantic interaction between the first two sequences
    if (NUM_SEQUENCES > 1) {
        romantic_interaction(sequences[0], sequences[1]);
    }

    // Print a farewell message
    printf("As the stars twinkle above and the night whispers sweet nothings,\n");
    printf("May all strands of DNA find their perfect match.\n");

    return 0;
}