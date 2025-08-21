//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LENGTH 100 // length of DNA sequence
#define ERROR_RATE 0.01 // error rate for sequencing

typedef enum { A, C, G, T } Nucleotide;

void generate_sequence(Nucleotide *sequence) {
    for (int i = 0; i < LENGTH; i++) {
        sequence[i] = (Nucleotide)rand() % 4;
    }
}

void print_sequence(Nucleotide *sequence) {
    for (int i = 0; i < LENGTH; i++) {
        switch (sequence[i]) {
            case A: printf("A"); break;
            case C: printf("C"); break;
            case G: printf("G"); break;
            case T: printf("T"); break;
        }
    }
    printf("\n");
}

void correct_errors(Nucleotide *original, Nucleotide *corrected) {
    for (int i = 0; i < LENGTH; i++) {
        corrected[i] = original[i];
        if (rand() % 100 < ERROR_RATE * 100) {
            corrected[i] = (Nucleotide)(rand() % 4);
        }
    }

    for (int i = 0; i < LENGTH; i++) {
        for (int j = i + 1; j < LENGTH; j++) {
            if (abs(i - j) <= 5 && corrected[i] != corrected[j]) {
                if (corrected[i] == corrected[j]) { // mismatch
                    if (i > 0 && (corrected[i - 1] == corrected[i] || corrected[i - 1] == corrected[i] - 1)) { // previous is same or diff by 1
                        corrected[i] = corrected[j];
                    } else if (i < LENGTH - 1 && (corrected[i + 1] == corrected[i] || corrected[i + 1] == corrected[i] + 1)) { // next is same or diff by 1
                        corrected[j] = corrected[i];
                    }
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Nucleotide original[LENGTH];
    Nucleotide corrected[LENGTH];

    generate_sequence(original);
    printf("Original sequence:\n");
    print_sequence(original);

    generate_sequence(corrected);
    printf("Error-prone sequence:\n");
    print_sequence(corrected);

    correct_errors(original, corrected);
    printf("Corrected sequence:\n");
    print_sequence(corrected);

    return 0;
}