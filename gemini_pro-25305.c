//GEMINI-pro DATASET v1.0 Category: Genome Sequencing Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FASTA_LINE_WIDTH 80

void generate_random_nucleotide(char *nucleotide) {
    int rand_num = rand() % 4;
    switch (rand_num) {
        case 0:
            *nucleotide = 'A';
            break;
        case 1:
            *nucleotide = 'C';
            break;
        case 2:
            *nucleotide = 'G';
            break;
        case 3:
            *nucleotide = 'T';
            break;
    }
}

void write_fasta_header(FILE *output, int sequence_length) {
    fprintf(output, ">generated_sequence\n");
    int num_line_breaks = sequence_length / FASTA_LINE_WIDTH;
    for (int i = 0; i < num_line_breaks; i++) {
        fprintf(output, "\n");
    }
}

void write_fasta_sequence(FILE *output, int sequence_length) {
    for (int i = 0; i < sequence_length; i++) {
        char nucleotide;
        generate_random_nucleotide(&nucleotide);
        fprintf(output, "%c", nucleotide);
        if ((i + 1) % FASTA_LINE_WIDTH == 0) {
            fprintf(output, "\n");
        }
    }
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Open output file
    FILE *output = fopen("generated_sequence.fasta", "w");

    // Write FASTA header
    write_fasta_header(output, 10000);

    // Write FASTA sequence
    write_fasta_sequence(output, 10000);

    // Close output file
    fclose(output);

    return 0;
}