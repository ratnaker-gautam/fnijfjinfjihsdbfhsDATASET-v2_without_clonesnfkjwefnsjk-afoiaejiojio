//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_GENOME_LENGTH 1000
#define SEQUENCE_COUNT 100

// Function to generate a random nucleotide sequence
void generate_sequence(char *sequence, int length) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0';
}

// Function to calculate the GC content of a sequence
float calculate_gc_content(const char *sequence) {
    int gc_count = 0;
    int length = strlen(sequence);
    for (int i = 0; i < length; i++) {
        if (sequence[i] == 'G' || sequence[i] == 'C') {
            gc_count++;
        }
    }
    return (float)gc_count / length * 100;
}

// Function to simulate sequencing reads with potential errors
void create_sequencing_reads(const char *sequence, char (*reads)[MAX_GENOME_LENGTH], int read_length) {
    int sequence_length = strlen(sequence);
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        int start = rand() % (sequence_length - read_length + 1);
        for (int j = 0; j < read_length; j++) {
            // Introduce random errors (mutations)
            if (rand() % 100 < 5) { // 5% chance to mutate
                char random_nucleotide = "ACGT"[rand() % 4];
                reads[i][j] = random_nucleotide;
            } else {
                reads[i][j] = sequence[start + j];
            }
        }
        reads[i][read_length] = '\0';
    }
}

// Function to output the generated sequences and their GC content
void print_sequences_with_gc_content(char (*reads)[MAX_GENOME_LENGTH], int read_length) {
    printf("Generated Sequencing Reads with GC Content:\n");
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        float gc_content = calculate_gc_content(reads[i]);
        printf("Read %d: %s | GC Content: %.2f%%\n", i + 1, reads[i], gc_content);
    }
}

int main() {
    srand(time(NULL));

    char genome[MAX_GENOME_LENGTH + 1];
    generate_sequence(genome, MAX_GENOME_LENGTH);
    
    printf("Generated Genome Sequence: %s\n", genome);
    float gc_content_genome = calculate_gc_content(genome);
    printf("GC Content of the Genome: %.2f%%\n", gc_content_genome);

    int read_length = 100; // Define the length of each read
    char sequencing_reads[SEQUENCE_COUNT][MAX_GENOME_LENGTH + 1];
    
    create_sequencing_reads(genome, sequencing_reads, read_length);
    print_sequences_with_gc_content(sequencing_reads, read_length);

    return 0;
}