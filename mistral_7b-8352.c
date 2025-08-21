//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BASES 4
#define HASH_SIZE 1000003

typedef struct {
    int start;
    int end;
} Sequence;

typedef struct {
    int key;
    Sequence seq;
} HashEntry;

unsigned long long hash(char *str) {
    unsigned long long hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % HASH_SIZE;
}

void print_sequence(Sequence seq) {
    printf("%d-%d", seq.start, seq.end);
}

void print_hash_table(HashEntry *table, int size) {
    int i;

    for (i = 0; i < size; i++) {
        if (table[i].key != -1) {
            printf("| %d: ", i);
            print_sequence(table[i].seq);
            printf("\n");
        }
    }
}

int main() {
    int i, j, len, n_sequences;
    char *input, *token;
    HashEntry *table = calloc(HASH_SIZE, sizeof(HashEntry));

    scanf("%d", &n_sequences);

    input = malloc(1024);

    for (i = 0; i < n_sequences; i++) {
        gets(input);
        len = strlen(input);

        Sequence seq = {i, i + len};
        table[hash(input)] = (HashEntry) {hash(input), seq};
    }

    print_hash_table(table, HASH_SIZE);

    free(input);
    free(table);

    return 0;
}