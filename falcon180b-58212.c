//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000000
#define MAX_READ_LENGTH 100
#define MAX_NUM_READS 1000

// Data structures for storing genome and reads
typedef struct {
    char *sequence;
    int length;
} Genome;

typedef struct {
    char *sequence;
    int length;
    int start_pos;
} Read;

// Function for generating random DNA sequence
void generate_random_dna(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = 'A' + rand() % 4; // A, C, G, or T
    }
    sequence[length] = '\0';
}

// Function for generating random reads from the genome
void generate_reads(Genome *genome, Read *reads, int num_reads) {
    srand(time(NULL));

    for (int i = 0; i < num_reads; i++) {
        reads[i].sequence = malloc(MAX_READ_LENGTH * sizeof(char));
        reads[i].length = rand() % MAX_READ_LENGTH + 1;
        generate_random_dna(reads[i].sequence, reads[i].length);
        reads[i].start_pos = rand() % genome->length;
    }
}

// Function for printing the genome and reads
void print_genome_and_reads(Genome *genome, Read *reads, int num_reads) {
    printf("Genome sequence:\n%s\n", genome->sequence);

    for (int i = 0; i < num_reads; i++) {
        printf("Read %d: %s\nStart position: %d\n", i+1, reads[i].sequence, reads[i].start_pos);
    }
}

int main() {
    // Initialize genome and reads
    Genome genome;
    Read reads[MAX_NUM_READS];

    // Set genome sequence
    genome.sequence = "AGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCT";
    genome.length = strlen(genome.sequence);

    // Generate random reads
    int num_reads = rand() % MAX_NUM_READS + 1;
    generate_reads(&genome, reads, num_reads);

    // Print genome and reads
    print_genome_and_reads(&genome, reads, num_reads);

    return 0;
}