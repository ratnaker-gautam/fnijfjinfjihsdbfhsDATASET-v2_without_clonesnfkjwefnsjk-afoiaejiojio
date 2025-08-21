//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10
#define BASES "ACGT" 

void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = BASES[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

void print_sequences(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    printf("Generated Genome Sequences:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

void calculate_gc_content(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    printf("\nGC Content in Each Sequence:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int gc_count = 0;
        for (int j = 0; j < SEQUENCE_LENGTH; j++) {
            if (sequences[i][j] == 'G' || sequences[i][j] == 'C') {
                gc_count++;
            }
        }
        double gc_content = (double)gc_count / SEQUENCE_LENGTH * 100;
        printf("Sequence %d GC Content: %.2f%%\n", i + 1, gc_content);
    }
}

int main() {
    // Seed the random number generator
    srand(time(0));
    
    // Array to hold the sequences
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];

    // Generate random sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_sequence(sequences[i], SEQUENCE_LENGTH);
    }

    // Print the sequences
    print_sequences(sequences);

    // Calculate and print GC content of each sequence
    calculate_gc_content(sequences);
    
    return 0;
}