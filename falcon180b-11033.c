//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_ALPHABET_SIZE 26

// Define the DNA alphabet
char dna_alphabet[] = "ACGT";

// Function to generate a random DNA sequence
void generate_sequence(char* sequence, int length) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        sequence[i] = dna_alphabet[rand() % strlen(dna_alphabet)];
    }
    sequence[length] = '\0';
}

// Function to print a DNA sequence
void print_sequence(char* sequence) {
    printf("%s\n", sequence);
}

// Function to reverse a DNA sequence
void reverse_sequence(char* sequence) {
    int length = strlen(sequence);
    for (int i = 0; i < length / 2; i++) {
        char temp = sequence[i];
        sequence[i] = sequence[length - i - 1];
        sequence[length - i - 1] = temp;
    }
}

// Function to complement a DNA sequence
void complement_sequence(char* sequence) {
    int length = strlen(sequence);
    for (int i = 0; i < length; i++) {
        if (sequence[i] == 'A') {
            sequence[i] = 'T';
        } else if (sequence[i] == 'C') {
            sequence[i] = 'G';
        } else if (sequence[i] == 'G') {
            sequence[i] = 'C';
        } else if (sequence[i] == 'T') {
            sequence[i] = 'A';
        }
    }
}

int main() {
    // Generate a random DNA sequence
    char sequence[MAX_SEQUENCE_LENGTH];
    generate_sequence(sequence, rand() % MAX_SEQUENCE_LENGTH + 1);

    // Print the original sequence
    printf("Original sequence:\n");
    print_sequence(sequence);

    // Reverse the sequence
    reverse_sequence(sequence);
    printf("Reversed sequence:\n");
    print_sequence(sequence);

    // Complement the sequence
    complement_sequence(sequence);
    printf("Complement sequence:\n");
    print_sequence(sequence);

    return 0;
}