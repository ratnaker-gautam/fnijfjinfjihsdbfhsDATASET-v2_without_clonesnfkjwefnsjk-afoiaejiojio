//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 1000
#define READ_LENGTH 100
#define NUM_READS 10

char generate_random_nucleotide() {
    int rand_num = rand() % 4;
    switch(rand_num) {
        case 0: return 'A';
        case 1: return 'C';
        case 2: return 'G';
        case 3: return 'T';
        default: return 'N'; // Should never reach here
    }
}

void generate_random_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = generate_random_nucleotide();
    }
    sequence[length] = '\0'; // Null-terminate the string
}

void create_reads(char* original_sequence, char reads[NUM_READS][READ_LENGTH + 1]) {
    for (int i = 0; i < NUM_READS; i++) {
        int start = rand() % (SEQUENCE_LENGTH - READ_LENGTH); // Avoid overflow
        strncpy(reads[i], &original_sequence[start], READ_LENGTH);
        reads[i][READ_LENGTH] = '\0'; // Null-terminate each read
    }
}

void print_sequence(const char* title, const char* sequence) {
    printf("%s: %s\n", title, sequence);
}

void simulate_genome_sequencing() {
    char original_sequence[SEQUENCE_LENGTH + 1];
    char reads[NUM_READS][READ_LENGTH + 1];

    generate_random_sequence(original_sequence, SEQUENCE_LENGTH);
    
    print_sequence("Original Genome Sequence", original_sequence);

    create_reads(original_sequence, reads);

    for (int i = 0; i < NUM_READS; i++) {
        char read_title[50];
        snprintf(read_title, sizeof(read_title), "Read %d", i + 1);
        print_sequence(read_title, reads[i]);
    }

    // A simple assembly simulation
    printf("\nSimulated Assembly (Naive):\n");
    for (int i = 0; i < NUM_READS; i++) {
        // Print each read to represent the naive assembly
        printf("%s", reads[i]);
        if (i < NUM_READS - 1) {
            printf("...");
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    simulate_genome_sequencing();
    return 0;
}