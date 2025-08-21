//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char base;
    int count;
} base_t;

void seq_read(char *seq, int *len) {
    FILE *fp;
    char c;
    int pos = 0;

    fp = fopen("sequencing_data.txt", "r");
    if (!fp) {
        printf("Error: Unable to open file!\n");
        exit(1);
    }

    while ((c = fgetc(fp)) != EOF) {
        seq[pos] = c;
        if (c == '\n') {
            seq[pos] = '\0';
            *len = pos;
            break;
        }
        pos++;
    }

    fclose(fp);
}

void seq_analyze(char *seq, base_t bases[4]) {
    int len = strlen(seq);
    int pos;

    for (int i = 0; i < 4; i++) bases[i].count = 0;

    for (int i = 0; i < len; i++) {
        switch (seq[i]) {
            case 'A': bases[0].count++; break;
            case 'C': bases[1].count++; break;
            case 'G': bases[2].count++; break;
            case 'T': bases[3].count++; break;
            default: printf("Error: Invalid base detected!\n"); exit(1);
        }
    }
}

void print_result(base_t bases[4]) {
    printf("\nBase Count:\n");
    for (int i = 0; i < 4; i++) {
        printf("Base %c: %d\n", i + 'A', bases[i].count);
    }
}

int main(void) {
    srand(time(NULL));

    char seq[256];
    int seq_len;
    base_t bases[4];

    seq_read(seq, &seq_len);

    if (seq_len < 1) {
        printf("Error: Sequence not found!\n");
        return 1;
    }

    printf("Sequence: %s\n", seq);
    seq_analyze(seq, bases);
    print_result(bases);

    // Surprised bonus round!
    int random_base = rand() % 4;
    printf("\nRandom Base: %c\n", random_base + 'A');

    return 0;
}