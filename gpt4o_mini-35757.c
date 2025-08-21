//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 1000
#define NUM_READS 10
#define READ_LENGTH 100
#define MAX_ERROR_RATE 5

// Function to generate a random DNA sequence
void generate_dna_sequence(char *sequence, int length) {
    char nucleotides[] = {'A', 'T', 'C', 'G'};
    for(int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // null-terminate the string
}

// Function to create sequencing reads from a DNA sequence
void create_sequencing_reads(char *sequence, char reads[NUM_READS][READ_LENGTH + 1], int read_length) {
    for (int i = 0; i < NUM_READS; i++) {
        int start = rand() % (SEQUENCE_LENGTH - read_length);
        strncpy(reads[i], &sequence[start], read_length);
        reads[i][read_length] = '\0'; // null-terminate the string
        
        // Introduce random errors into the reads
        for (int j = 0; j < read_length; j++) {
            if (rand() % MAX_ERROR_RATE == 0) {
                char original = reads[i][j];
                // Change to a random nucleotide
                reads[i][j] = "ATCG"[rand() % 4];
                // Ensure the nucleotide is different from the original
                while (reads[i][j] == original) {
                    reads[i][j] = "ATCG"[rand() % 4];
                }
            }
        }
    }
}

// Function to save the DNA sequence and reads to files
void save_to_file(char *sequence, char reads[NUM_READS][READ_LENGTH + 1]) {
    FILE *seq_file = fopen("dna_sequence.txt", "w");
    if (seq_file == NULL) {
        perror("Unable to open dna_sequence.txt");
        return;
    }
    fprintf(seq_file, "DNA Sequence:\n%s\n", sequence);
    fclose(seq_file);

    FILE *reads_file = fopen("sequencing_reads.txt", "w");
    if (reads_file == NULL) {
        perror("Unable to open sequencing_reads.txt");
        return;
    }
    fprintf(reads_file, "Sequencing Reads:\n");
    for (int i = 0; i < NUM_READS; i++) {
        fprintf(reads_file, "%s\n", reads[i]);
    }
    fclose(reads_file);
}

// Main function to drive the simulation
int main() {
    srand(time(NULL)); // Seed random number generator

    char dna_sequence[SEQUENCE_LENGTH + 1];
    generate_dna_sequence(dna_sequence, SEQUENCE_LENGTH);

    char sequencing_reads[NUM_READS][READ_LENGTH + 1];
    create_sequencing_reads(dna_sequence, sequencing_reads, READ_LENGTH);

    save_to_file(dna_sequence, sequencing_reads);

    printf("DNA sequence and sequencing reads have been generated.\n");
    printf("Check 'dna_sequence.txt' and 'sequencing_reads.txt' for more details.\n");

    return 0;
}