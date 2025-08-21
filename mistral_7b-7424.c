//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    char base;
    int count;
} base_t;

void read_sequence(FILE *fp, char *sequence, int *length) {
    int i = 0;
    char c;

    while ((c = fgetc(fp)) != EOF) {
        sequence[i] = c;
        i++;
        if (c == '\n') {
            sequence[i] = '\0';
            *length = i;
            break;
        }
    }
}

void count_bases(char *sequence, int length, base_t bases[]) {
    int i;

    memset(bases, 0, sizeof(base_t) * 5);

    for (i = 0; i < length; i++) {
        switch (sequence[i]) {
            case 'A':
                bases[0].count++;
                break;
            case 'C':
                bases[1].count++;
                break;
            case 'G':
                bases[2].count++;
                break;
            case 'T':
                bases[3].count++;
                break;
            case 'N':
                bases[4].count++;
                break;
        }
    }
}

void print_bases(base_t bases[]) {
    int i;

    printf("\nBase counts:\n");

    for (i = 0; i < 5; i++) {
        printf("Base %c: %d\n", bases[i].base, bases[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char sequence[1000];
    int length;
    base_t bases[5];

    if (argc != 2) {
        printf("Usage: %s <sequence.txt>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    read_sequence(fp, sequence, &length);
    count_bases(sequence, length, bases);
    print_bases(bases);

    fclose(fp);

    return 0;
}