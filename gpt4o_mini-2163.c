//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SEQUENCE_LENGTH 100

char generate_random_nucleotide() {
    int random_value = rand() % 4;
    switch (random_value) {
        case 0: return 'A';
        case 1: return 'C';
        case 2: return 'G';
        case 3: return 'T';
        default: return 'A'; // Fallback, should never hit this
    }
}

void generate_sequence(char *sequence, int index) {
    if (index < SEQUENCE_LENGTH) {
        sequence[index] = generate_random_nucleotide();
        generate_sequence(sequence, index + 1);
    }
}

void count_nucleotides(const char *sequence, int count[4], int index) {
    if (index < SEQUENCE_LENGTH) {
        switch (sequence[index]) {
            case 'A': count[0]++; break;
            case 'C': count[1]++; break;
            case 'G': count[2]++; break;
            case 'T': count[3]++; break;
        }
        count_nucleotides(sequence, count, index + 1);
    }
}

void print_nucleotide_counts(int count[4]) {
    printf("Nucleotide Counts:\n");
    printf("A: %d\n", count[0]);
    printf("C: %d\n", count[1]);
    printf("G: %d\n", count[2]);
    printf("T: %d\n", count[3]);
}

int main() {
    srand(time(NULL)); // Seed for randomness
    char sequence[SEQUENCE_LENGTH];
    int nucleotide_count[4] = {0}; // A, C, G, T

    generate_sequence(sequence, 0);
    
    printf("Generated DNA Sequence: ");
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        printf("%c", sequence[i]);
    }
    printf("\n");

    count_nucleotides(sequence, nucleotide_count, 0);
    print_nucleotide_counts(nucleotide_count);

    return 0;
}