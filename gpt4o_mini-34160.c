//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define BASES "ACGT"

char* generate_random_base_sequence(int length) {
    char* sequence = (char*)malloc((length + 1) * sizeof(char));
    if (!sequence) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < length; i++) {
        sequence[i] = BASES[rand() % 4]; // Generate A, C, G, or T
    }
    sequence[length] = '\0'; // Null-terminate the string
    return sequence;
}

void introduce_mutations(char* sequence, int mutation_rate) {
    srand(time(NULL)); // Seed with current time for randomness
    for (int i = 0; i < strlen(sequence); i++) {
        if (rand() % 100 < mutation_rate) { // Check if mutation occurs
            char new_base;
            do {
                new_base = BASES[rand() % 4]; // Generate a random base
            } while (new_base == sequence[i]); // Ensure it's a different base
            sequence[i] = new_base; // Mutate the base
        }
    }
}

void simulate_sequencing(char* sequence) {
    printf("Simulating sequencing...\n");
    sleep(1); // Simulating a delay
    for (int i = 0; i < strlen(sequence); i++) {
        printf("%c", sequence[i]);
        if ((i + 1) % 50 == 0) { // New line every 50 bases
            printf("\n");
        }
        fflush(stdout); // Ensure immediate output
        usleep(100000); // Simulating the time delay in sequencing
    }
    printf("\nSequencing completed successfully.\n");
}

void analyze_genome(const char* sequence) {
    int counts[4] = {0}; // To count A, C, G, T
    for (int i = 0; i < strlen(sequence); i++) {
        switch (sequence[i]) {
            case 'A': counts[0]++; break;
            case 'C': counts[1]++; break;
            case 'G': counts[2]++; break;
            case 'T': counts[3]++; break;
        }
    }
    printf("Genome Analysis:\n");
    printf("A: %d\nC: %d\nG: %d\nT: %d\n", counts[0], counts[1], counts[2], counts[3]);
}

int main() {
    srand(time(NULL)); // Initialize random seed
    int length = MAX_GENOME_LENGTH;
    int mutation_rate = 5; // Mutation rate percentage

    printf("Welcome to the Genome Sequencing Simulator!\n");
    
    char* genome_sequence = generate_random_base_sequence(length);
    printf("Generated genome sequence of length %d.\n", length);
    
    introduce_mutations(genome_sequence, mutation_rate);
    printf("Introduced mutations with a mutation rate of %d%%.\n", mutation_rate);
    
    simulate_sequencing(genome_sequence);
    
    analyze_genome(genome_sequence);
    
    free(genome_sequence); // Free the allocated memory
    return 0;
}