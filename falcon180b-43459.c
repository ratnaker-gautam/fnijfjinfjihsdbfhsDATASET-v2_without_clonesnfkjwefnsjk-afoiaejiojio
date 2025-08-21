//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 1000000

char *generate_random_dna_sequence(int length) {
    char *sequence = malloc(length + 1);
    if (sequence == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }
    memset(sequence, 'N', length);
    sequence[length] = '\0';
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        int random_index = rand() % 4;
        switch (random_index) {
            case 0:
                sequence[i] = 'A';
                break;
            case 1:
                sequence[i] = 'C';
                break;
            case 2:
                sequence[i] = 'G';
                break;
            case 3:
                sequence[i] = 'T';
                break;
            default:
                printf("Error: Invalid random index.\n");
                exit(1);
        }
    }
    return sequence;
}

void print_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        printf("%c", sequence[i]);
    }
    printf("\n");
}

int main() {
    int sequence_length = MAX_SEQUENCE_LENGTH;
    char *sequence = generate_random_dna_sequence(sequence_length);
    printf("Random DNA sequence of length %d:\n", sequence_length);
    print_sequence(sequence, sequence_length);
    free(sequence);
    return 0;
}