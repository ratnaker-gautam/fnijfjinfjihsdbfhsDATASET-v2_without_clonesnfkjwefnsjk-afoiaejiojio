//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define NUM_SEQUENCES 10
#define ERROR_RATE 0.01 // 1% error rate

const char NUCLEOTIDES[] = {'A', 'T', 'C', 'G'};

// Function to generate a random DNA sequence
void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = NUCLEOTIDES[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to introduce random sequencing errors
void introduce_errors(char *sequence, float error_rate) {
    for (int i = 0; i < strlen(sequence); i++) {
        if ((float)rand() / RAND_MAX < error_rate) {
            char original = sequence[i];
            // Change to a different nucleotide
            char new_nucleotide;
            do {
                new_nucleotide = NUCLEOTIDES[rand() % 4];
            } while (new_nucleotide == original);
            sequence[i] = new_nucleotide;
        }
    }
}

// Function to print DNA sequence statistics
void print_statistics(const char *sequence) {
    int count[4] = {0}; // A, T, C, G counts
    for (int i = 0; i < strlen(sequence); i++) {
        switch (sequence[i]) {
            case 'A': count[0]++; break;
            case 'T': count[1]++; break;
            case 'C': count[2]++; break;
            case 'G': count[3]++; break;
        }
    }
    
    printf("A: %d, T: %d, C: %d, G: %d\n", count[0], count[1], count[2], count[3]);
    float total = strlen(sequence);
    printf("A frequency: %.2f%%\n", (count[0] / total) * 100);
    printf("T frequency: %.2f%%\n", (count[1] / total) * 100);
    printf("C frequency: %.2f%%\n", (count[2] / total) * 100);
    printf("G frequency: %.2f%%\n", (count[3] / total) * 100);
}

// Function to run the genome sequencing simulation
void run_simulation() {
    srand(time(NULL));
    char sequences[NUM_SEQUENCES][MAX_GENOME_LENGTH + 1];

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Generating sequence %d...\n", i + 1);
        generate_random_sequence(sequences[i], MAX_GENOME_LENGTH);
        printf("Original sequence: %s\n", sequences[i]);

        // Introduce errors
        introduce_errors(sequences[i], ERROR_RATE);
        printf("Sequenced with errors: %s\n", sequences[i]);

        // Print sequence statistics
        printf("Statistics for sequence %d:\n", i + 1);
        print_statistics(sequences[i]);
        printf("\n"); // New line for readability
    }
}

// Main function
int main() {
    printf("Welcome to the DNA Genome Sequencing Simulator!\n");
    run_simulation();
    return 0;
}