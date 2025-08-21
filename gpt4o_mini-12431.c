//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DNA_LENGTH 100 // Length of the generated DNA strand
#define NUM_SEQUENCES 5 // Number of subsequences to search for
#define SEQUENCE_LENGTH 5 // Length of each subsequence

// Function to generate a random DNA sequence
void generate_random_dna(char *dna, int length) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < length; i++) {
        int randIndex = rand() % 4; // Get a random index from 0 to 3
        dna[i] = nucleotides[randIndex]; // Assign a random nucleotide
    }
    dna[length] = '\0'; // Null-terminate the string
}

// Function to check if a subsequence exists in the DNA sequence
int contains_subsequence(const char *dna, const char *subseq) {
    return strstr(dna, subseq) != NULL;
}

// Function to print the results of the subsequence search
void print_results(const char *dna, char subsequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    printf("DNA Sequence: %s\n\n", dna);
    printf("Subsequence Search Results:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        if (contains_subsequence(dna, subsequences[i])) {
            printf("Subsequence '%s' found in the DNA sequence.\n", subsequences[i]);
        } else {
            printf("Subsequence '%s' NOT found in the DNA sequence.\n", subsequences[i]);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Generate a random DNA sequence
    char dna[DNA_LENGTH + 1];
    generate_random_dna(dna, DNA_LENGTH);

    // Define some subsequences to search for
    char subsequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1] = {
        "ACG",
        "TGA",
        "CGT",
        "GTA",
        "AAC"
    };

    // Print the results of searching for subsequences
    print_results(dna, subsequences);

    return 0;
}