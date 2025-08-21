//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_READ_LENGTH 100
#define NUM_READS 10000

// Function prototypes
void generate_sequence(char* seq, int length);
void generate_reads(char* seq, int length, char** reads, int num_reads);
void print_reads(char** reads, int num_reads);

int main(void) {
    char sequence[MAX_SEQUENCE_LENGTH];
    char* reads[NUM_READS];
    int num_reads = 0;
    int i;

    // Generate random DNA sequence
    generate_sequence(sequence, MAX_SEQUENCE_LENGTH);

    // Generate reads from the sequence
    generate_reads(sequence, MAX_SEQUENCE_LENGTH, reads, NUM_READS);

    // Print the reads
    printf("Sequence:\n%s\n", sequence);
    printf("Reads:\n");
    for (i = 0; i < num_reads; i++) {
        printf("%s\n", reads[i]);
    }

    return 0;
}

// Generates a random DNA sequence of given length
void generate_sequence(char* seq, int length) {
    char bases[] = "ACGT";
    srand(time(NULL));
    int i;

    for (i = 0; i < length; i++) {
        seq[i] = bases[rand() % 4];
    }

    seq[length] = '\0';
}

// Generates random reads from the given sequence
void generate_reads(char* seq, int length, char** reads, int num_reads) {
    char* read;
    int read_length;
    int i;

    for (i = 0; i < num_reads; i++) {
        read_length = rand() % MAX_READ_LENGTH + 1;
        read = malloc(read_length + 1);

        int start_pos = rand() % length;
        int end_pos = start_pos + read_length - 1;

        if (end_pos > length - 1) {
            end_pos = length - 1;
        }

        strncpy(read, seq + start_pos, read_length);
        read[read_length] = '\0';

        reads[i] = read;
    }
}

// Prints the generated reads
void print_reads(char** reads, int num_reads) {
    int i;

    for (i = 0; i < num_reads; i++) {
        printf("%s\n", reads[i]);
    }
}