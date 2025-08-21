//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 1000   // Maximum length for the DNA sequence
#define NUM_SIMULATIONS 5           // Number of simulations we will run

void generate_random_sequence(char *sequence, int length) {
    const char nucleotides[] = {'A', 'T', 'C', 'G'}; // The four nucleotides
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4]; // Randomly select a nucleotide
    }
    sequence[length] = '\0'; // Null-terminate the string
}

void calculate_statistics(const char *sequence, int length) {
    int counts[4] = {0}; // A, T, C, G counts
    for (int i = 0; i < length; i++) {
        if (sequence[i] == 'A') counts[0]++;
        else if (sequence[i] == 'T') counts[1]++;
        else if (sequence[i] == 'C') counts[2]++;
        else if (sequence[i] == 'G') counts[3]++;
    }
    
    printf("\nStatistics of DNA Sequence:\n");
    printf("A: %d (%.2f%%)\n", counts[0], (counts[0] / (float)length) * 100);
    printf("T: %d (%.2f%%)\n", counts[1], (counts[1] / (float)length) * 100);
    printf("C: %d (%.2f%%)\n", counts[2], (counts[2] / (float)length) * 100);
    printf("G: %d (%.2f%%)\n", counts[3], (counts[3] / (float)length) * 100);
    printf("Total Length: %d\n", length);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    char sequence[MAX_SEQUENCE_LENGTH + 1]; // +1 for the null-terminator

    printf("Welcome to the DNA Genome Sequencing Simulator!\n");
    printf("Generating random DNA sequences...\n");

    for (int sim = 1; sim <= NUM_SIMULATIONS; sim++) {
        int length = rand() % (MAX_SEQUENCE_LENGTH - 1) + 1; // Random length between 1 and MAX_SEQUENCE_LENGTH
        printf("\nSimulation %d:\n", sim);
        generate_random_sequence(sequence, length);
        printf("Generated Sequence: %s\n", sequence);
        calculate_statistics(sequence, length);
    }

    printf("\nThanks for using the DNA Genome Sequencing Simulator! Happy sequencing!\n");
    return 0;
}