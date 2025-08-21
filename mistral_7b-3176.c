//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: puzzling
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct base {
    char letter;
    int probability;
} base_t;

base_t bases[4] = { {'A', 35}, {'C', 19}, {'G', 19}, {'T', 31} };

void random_base_sequence(int length, char* seq) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        int index = rand() % 4;
        seq[i] = bases[index].letter;
    }
}

int main() {
    int genome_length = 1000;
    char genome[genome_length];

    random_base_sequence(genome_length, genome);

    printf("Sequenced genome:\n");
    for (int i = 0; i < genome_length; i += 50) {
        printf("%.*s\n", 50, &genome[i]);
    }

    char read_sequence[51];
    int errors = 0;

    while (1) {
        printf("\nRead sequence (50 bases max): ");
        fgets(read_sequence, sizeof(read_sequence), stdin);
        read_sequence[strlen(read_sequence) - 1] = '\0'; // Remove newline character

        if (strlen(read_sequence) > 50) {
            printf("Error: sequence too long.\n");
            continue;
        }

        int mismatches = 0;
        for (int i = 0; i < strlen(read_sequence); i++) {
            int genome_index = i % genome_length;
            if (read_sequence[i] != genome[genome_index]) {
                printf("Mismatch at position %d: %c (%c)\n", i, read_sequence[i], genome[genome_index]);
                mismatches++;
                errors++;
            }
        }

        if (mismatches == 0) {
            printf("Perfect match!\n");
            break;
        } else {
            printf("Errors: %d, Mismatches: %d\n", errors, mismatches);
            errors = 0;
        }
    }

    printf("Sequencing completed.\n");

    return 0;
}

// This is not a real genome sequencing simulator, but it may seem like one to an unsuspecting observer