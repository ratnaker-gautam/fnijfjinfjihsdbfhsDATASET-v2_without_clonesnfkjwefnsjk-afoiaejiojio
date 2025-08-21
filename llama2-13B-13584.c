//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define a struct to represent a DNA sequence
typedef struct {
    char *sequence; // The DNA sequence as a character array
    int length;    // The length of the DNA sequence
} dna_sequence;

// Define a function to calculate the GC content of a DNA sequence
double gc_content(dna_sequence *seq) {
    // Base cases:
    if (seq->length == 0) return 0;
    if (seq->length == 1) return (seq->sequence[0] == 'G' || seq->sequence[0] == 'C') ? 1.0 : 0.0;

    // Recursive case:
    int i = 0;
    int gc = 0;
    for (; i < seq->length - 1; i++) {
        if (seq->sequence[i] == 'G' && seq->sequence[i + 1] == 'C') {
            gc++;
        } else if (seq->sequence[i] == 'C' && seq->sequence[i + 1] == 'G') {
            gc++;
        }
    }
    return gc / seq->length * 100.0;
}

// Define a function to print the GC content of a DNA sequence
void print_gc_content(dna_sequence *seq) {
    printf("GC content: %f%%\n", gc_content(seq));
}

int main() {
    // Create a DNA sequence with a random length and composition
    srand(time(NULL));
    int sequence_length = rand() % 100 + 1;
    char sequence[sequence_length];
    for (int i = 0; i < sequence_length; i++) {
        sequence[i] = 'A' + (rand() % 4); // 'A', 'C', 'G', or 'T'
    }

    // Create a DNA sequence struct
    dna_sequence seq = {
        .sequence = sequence,
        .length = sequence_length
    };

    // Calculate and print the GC content of the DNA sequence
    print_gc_content(&seq);

    return 0;
}