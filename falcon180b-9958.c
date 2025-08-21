//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 10000

// Function to generate a random DNA sequence
void generate_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        int choice = rand() % 4; // 0 = A, 1 = C, 2 = G, 3 = T
        switch (choice) {
            case 0:
                sequence[i] = 'A';
                break;
            case 1:
                sequence[i] = 'C';
                break;
            case 2:
                sequence[i] = 'G';
                break;
            case 3:
                sequence[i] = 'T';
                break;
        }
    }
    sequence[length] = '\0';
}

// Function to print the DNA sequence
void print_sequence(char* sequence) {
    int length = strlen(sequence);
    for (int i = 0; i < length; i++) {
        printf("%c", sequence[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Generate a random DNA sequence
    char sequence[MAX_SEQUENCE_LENGTH];
    generate_sequence(sequence, rand() % MAX_SEQUENCE_LENGTH + 1);

    // Print the original sequence
    printf("Original sequence:\n");
    print_sequence(sequence);

    // Reverse the sequence
    for (int i = 0; i < strlen(sequence) / 2; i++) {
        char temp = sequence[i];
        sequence[i] = sequence[strlen(sequence) - i - 1];
        sequence[strlen(sequence) - i - 1] = temp;
    }

    // Print the reversed sequence
    printf("Reversed sequence:\n");
    print_sequence(sequence);

    return 0;
}