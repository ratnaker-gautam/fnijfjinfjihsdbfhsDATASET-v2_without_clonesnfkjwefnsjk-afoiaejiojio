//Falcon2-11B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_CHARS 256

void print_sequence(char *sequence) {
    int i;
    for (i = 0; i < strlen(sequence); i++) {
        printf("%c", sequence[i]);
    }
    printf("\n");
}

void reverse_complement(char *sequence) {
    int i, j;
    char rev_complement[MAX_SEQUENCE_LENGTH];
    int len = strlen(sequence);
    for (i = 0; i < len; i++) {
        rev_complement[i] = 'N';
    }
    for (i = len - 1, j = 0; i >= 0; i--, j++) {
        if (sequence[i] == 'A') {
            rev_complement[j] = 'T';
        } else if (sequence[i] == 'T') {
            rev_complement[j] = 'A';
        } else if (sequence[i] == 'C') {
            rev_complement[j] = 'G';
        } else if (sequence[i] == 'G') {
            rev_complement[j] = 'C';
        } else {
            rev_complement[j] = 'N';
        }
    }
    strcpy(sequence, rev_complement);
}

int main() {
    char sequence[MAX_SEQUENCE_LENGTH];
    printf("Enter a DNA sequence: ");
    fgets(sequence, MAX_SEQUENCE_LENGTH, stdin);
    sequence[strcspn(sequence, "\n")] = '\0';
    printf("Original sequence: %s\n", sequence);

    reverse_complement(sequence);
    printf("Reverse complement sequence: %s\n", sequence);

    return 0;
}