//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 10000
#define MAX_ALPHABET_SIZE 26

// Function to generate a random DNA sequence of specified length
void generate_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = 'A' + rand() % 4; // 'A', 'C', 'G', or 'T'
    }
    sequence[length] = '\0';
}

int main() {
    srand(time(NULL)); // Seed the random number generator with current time

    // Define the alphabet (A, C, G, T)
    char alphabet[] = "ACGT";

    // Generate a random DNA sequence of length 10
    char sequence[MAX_SEQUENCE_LENGTH];
    generate_sequence(sequence, 10);

    // Print the sequence
    printf("Random DNA sequence of length 10:\n");
    printf("%s\n", sequence);

    // Reverse the sequence
    for (int i = 0; i < strlen(sequence); i++) {
        sequence[i] = 'N' + (int)sequence[i] - 'A' - 1;
    }

    // Print the reversed sequence
    printf("Reversed sequence:\n");
    printf("%s\n", sequence);

    // Complement the sequence
    for (int i = 0; i < strlen(sequence); i++) {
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

    // Print the complemented sequence
    printf("Complemented sequence:\n");
    printf("%s\n", sequence);

    return 0;
}