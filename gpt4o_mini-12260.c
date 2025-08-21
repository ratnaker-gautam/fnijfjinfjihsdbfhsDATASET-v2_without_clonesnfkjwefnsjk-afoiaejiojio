//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SEQUENCE_LENGTH 100
#define ERROR_RATE 0.05
#define BASES "ACGT"

// Function to generate a random base with a chance of introducing an error
char generate_base(float error_rate) {
    if ((float)rand() / RAND_MAX < error_rate) {
        // Introducing an error
        return BASES[rand() % 4]; // Randomly choose an incorrect base
    }
    return BASES[rand() % 4]; // Choose a correct base
}

// Function to create a surreal sequence
void create_genome_sequence(char *sequence, size_t length) {
    for (size_t i = 0; i < length; i++) {
        sequence[i] = generate_base(ERROR_RATE);
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to introduce surreal mutations
void mutate_sequence(char *sequence, size_t length) {
    for (size_t i = 0; i < length; i++) {
        if ((float)rand() / RAND_MAX < ERROR_RATE) {
            sequence[i] = BASES[rand() % 4]; // Change to a random base
        }
    }
}

// Function to simulate a cosmic dance of the bases
void dance_of_bases(char *sequence, size_t length) {
    printf("\nA Cosmic Dance of Bases:\n");
    for (size_t i = 0; i < length; i++) {
        printf("%c ", sequence[i]);
        // Simulate an ethereal pause
        if (i % 10 == 9) {
            usleep(200000); // Sleep for 0.2 sec after every 10 bases
            printf("\n");
        }
    }
    printf("\n\n");
}

// Function to find the frequency of each base
void frequency_of_bases(char *sequence, size_t length) {
    int counts[4] = {0}; // Count for A, C, G, T
    for (size_t i = 0; i < length; i++) {
        switch (sequence[i]) {
            case 'A': counts[0]++; break;
            case 'C': counts[1]++; break;
            case 'G': counts[2]++; break;
            case 'T': counts[3]++; break;
        }
    }
    printf("Base Frequencies:\n");
    printf("A: %d, C: %d, G: %d, T: %d\n", counts[0], counts[1], counts[2], counts[3]);
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    char *genome_sequence = malloc(SEQUENCE_LENGTH + 1); // Allocate memory for sequence
    
    if (genome_sequence == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }
    
    create_genome_sequence(genome_sequence, SEQUENCE_LENGTH); // Create initial sequence
    printf("Initial Sequence: %s\n", genome_sequence);
    
    mutate_sequence(genome_sequence, SEQUENCE_LENGTH); // Mutate the sequence
    printf("Mutated Sequence: %s\n", genome_sequence);
    
    dance_of_bases(genome_sequence, SEQUENCE_LENGTH); // The cosmic dance unfolds
    frequency_of_bases(genome_sequence, SEQUENCE_LENGTH); // Calculate base frequencies

    // Reflective conclusion on the nature of existence
    printf("\nIn the garden of genetic whispers,\n");
    printf("Where A meets T, and G entwines with C,\n");
    printf("The universe of life unfolds,\n");
    printf("A tapestry woven in the fabric of creation.\n");

    free(genome_sequence); // Don't forget to release the memory!
    return 0;
}