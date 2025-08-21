//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCES 10
#define MAX_LENGTH 100
#define NUCLEOTIDES "ACGT"

char generate_random_nucleotide() {
    return NUCLEOTIDES[rand() % 4];
}

void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = generate_random_nucleotide();
    }
    sequence[length] = '\0'; // Null terminate the string
}

float calculate_gc_content(const char *sequence) {
    int gc_count = 0;
    int length = strlen(sequence);
    for (int i = 0; i < length; i++) {
        if (sequence[i] == 'G' || sequence[i] == 'C') {
            gc_count++;
        }
    }
    return (float)gc_count / length * 100.0; // Return percentage
}

void print_sequence_info(const char *sequence, int index) {
    printf("Sequence %d: %s\n", index + 1, sequence);
    printf("GC Content: %.2f%%\n", calculate_gc_content(sequence));
}

void print_general_info(int total) {
    printf("\nTotal DNA sequences generated: %d\n", total);
    printf("Thank you for using the Genome Sequencing Simulator! 🎉\n");
    printf("Remember, every sequence is unique! 💖\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    char sequences[MAX_SEQUENCES][MAX_LENGTH + 1]; // Array to hold sequences
    int n_sequences = MAX_SEQUENCES;

    printf("Welcome to the Genome Sequencing Simulator! 🌟\n");
    printf("Let's generate some random DNA sequences!\n");

    // Generate random sequences
    for (int i = 0; i < n_sequences; i++) {
        int length = rand() % (MAX_LENGTH - 1) + 1; // Random length between 1 and MAX_LENGTH
        generate_random_sequence(sequences[i], length);
    }

    // Print sequence information
    for (int i = 0; i < n_sequences; i++) {
        print_sequence_info(sequences[i], i);
    }

    // Print general info
    print_general_info(n_sequences);

    return 0;
}