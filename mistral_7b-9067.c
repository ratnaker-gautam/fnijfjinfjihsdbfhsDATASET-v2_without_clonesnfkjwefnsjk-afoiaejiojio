//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TABLE_SIZE 10000

typedef struct {
    char sequence[21];
    int count;
} Sequence;

int hash(char *str) {
    int hash = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        hash += str[i];
    }
    return hash % TABLE_SIZE;
}

void insert(Sequence *table, char *sequence) {
    int index = hash(sequence);
    if (table[index].count == 0) {
        strcpy(table[index].sequence, sequence);
        table[index].count = 1;
    } else {
        table[index].count++;
    }
}

int main() {
    Sequence *table = (Sequence *)calloc(TABLE_SIZE, sizeof(Sequence));
    char *sequences[5] = {
        "ATCGATCGATCGATCGATCG",
        "CGTAGCGTAGCGTAGCGTAG",
        "TAGCTAGCTAGCTAGCTAGC",
        "ATCGATCGATCGATCGATCG",
        "CGTAGCGTAGCGTAGCGTAG"
    };

    for (int i = 0; i < 5; i++) {
        insert(table, sequences[i]);
    }

    printf("Sequences and their occurrences:\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].count > 0) {
            printf("%s: %d\n", table[i].sequence, table[i].count);
        }
    }

    free(table);
    return 0;
}