//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define LENGTH 100
#define ALPHABET_SIZE 4

typedef struct DNA_Sequence {
    char base[LENGTH];
    int length;
} DNA_Sequence;

void generate_random_dna(DNA_Sequence *sequence) {
    int i;

    for (i = 0; i < LENGTH; ++i) {
        sequence->base[i] = random() % ALPHABET_SIZE + 'A';
    }

    sequence->length = LENGTH;
}

void print_dna_sequence(const DNA_Sequence *sequence) {
    int i;

    for (i = 0; i < sequence->length; ++i) {
        printf("%c", sequence->base[i]);
    }

    printf("\nLength: %d\n", sequence->length);
}

void find_matching_base(const DNA_Sequence *reference, const DNA_Sequence *test, int *matches) {
    int reference_index = 0, test_index = 0, i;

    for (i = 0; i < reference->length && i < test->length; ++i) {
        if (reference->base[reference_index] == test->base[test_index]) {
            ++matches[reference->base[reference_index] - 'A'];
            ++reference_index;
            ++test_index;
        } else if (reference_index < reference->length) {
            ++test_index;
        } else {
            break;
        }
    }
}

int main() {
    DNA_Sequence reference, test;
    int matches[ALPHABET_SIZE] = {0};

    generate_random_dna(&reference);
    generate_random_dna(&test);

    printf("Reference Sequence:\n");
    print_dna_sequence(&reference);

    printf("Test Sequence:\n");
    print_dna_sequence(&test);

    find_matching_base(&reference, &test, matches);

    printf("\nMatching bases:\n");

    int i;
    for (i = 0; i < ALPHABET_SIZE; ++i) {
        if (matches[i] > 0) {
            printf("%c: %d\n", i + 'A', matches[i]);
        }
    }

    return 0;
}