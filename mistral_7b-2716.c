//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LENGTH 500
#define BASES 4
#define REFERENCE "ATCGATCGATCGATCG"

typedef struct {
    char base[LENGTH];
    int score;
} Sequence;

void generate_sequence(Sequence* seq) {
    int i;
    for (i = 0; i < LENGTH; i++) {
        seq->base[i] = BASES * (rand() % BASES);
    }
    seq->score = 0;
}

void compare_sequences(Sequence* a, Sequence* b) {
    int i, match = 0, mismatch = 0;
    for (i = 0; i < LENGTH; i++) {
        if (a->base[i] == b->base[i]) match++;
        else mismatch++;
    }

    a->score += match * 10;
    b->score += match * 10;

    a->score -= mismatch * 5;
    b->score -= mismatch * 5;
}

void print_sequence(Sequence* seq) {
    printf("Sequence: ");
    int i;
    for (i = 0; i < LENGTH; i++) printf("%c", seq->base[i]);
    printf("\nScore: %d\n", seq->score);
}

int main() {
    Sequence a, b;
    generate_sequence(&a);
    generate_sequence(&b);

    clock_t start = clock();
    compare_sequences(&a, &b);
    clock_t end = clock();

    printf("Reference: %s\n", REFERENCE);
    printf("Sequence A:\n");
    print_sequence(&a);
    printf("Sequence B:\n");
    print_sequence(&b);

    printf("Sequences match: ");
    if (strcmp(REFERENCE, a.base) == 0) printf("Yes\n");
    else printf("No\n");

    printf("Match percentage: %.2f%%\n", ((float)(strlen(strchr(a.base, 'M')) + strlen(strchr(b.base, 'M'))) / (2 * LENGTH) * 100));
    printf("Time taken: %f ms\n", (end - start) / (float)CLOCKS_PER_SEC);

    return 0;
}