//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQ_LENGTH 1000
#define NUM_SEQUENCES 10

void generate_random_sequence(char *sequence, int length) {
    const char *bases = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = bases[rand() % 4];
    }
    sequence[length] = '\0'; // Null terminate the string
}

void simulate_genome_sequencing(char sequences[NUM_SEQUENCES][MAX_SEQ_LENGTH], int length) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_sequence(sequences[i], length);
    }
}

void print_sequences(char sequences[NUM_SEQUENCES][MAX_SEQ_LENGTH]) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

void save_sequences_to_file(const char *filename, char sequences[NUM_SEQUENCES][MAX_SEQ_LENGTH]) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        fprintf(file, ">Sequence_%d\n", i + 1);
        fprintf(file, "%s\n", sequences[i]);
    }

    fclose(file);
    printf("Sequences saved to %s\n", filename);
}

void analyze_sequences(char sequences[NUM_SEQUENCES][MAX_SEQ_LENGTH]) {
    int total_length = 0;
    int gc_count = 0;

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        total_length += strlen(sequences[i]);
        for (int j = 0; sequences[i][j] != '\0'; j++) {
            if (sequences[i][j] == 'G' || sequences[i][j] == 'C') {
                gc_count++;
            }
        }
    }
    
    double gc_content = (double)gc_count / total_length * 100;
    printf("Total Length of Sequences: %d\n", total_length);
    printf("GC Content Percentage: %.2f%%\n", gc_content);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    char sequences[NUM_SEQUENCES][MAX_SEQ_LENGTH];

    printf("Simulating Genome Sequencing...\n");

    simulate_genome_sequencing(sequences, MAX_SEQ_LENGTH - 1);
    print_sequences(sequences);
    
    save_sequences_to_file("genome_sequences.txt", sequences);
    analyze_sequences(sequences);
    
    return 0;
}