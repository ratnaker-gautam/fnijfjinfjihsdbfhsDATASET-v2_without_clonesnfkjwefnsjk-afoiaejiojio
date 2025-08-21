//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 1000003
#define ALPHABET_SIZE 26

typedef struct {
    int count;
    char key[20];
} HashTableEntry;

int hash_func(char *str, int table_size) {
    int hash = 0;
    int i;

    for (i = 0; str[i]; i++)
        hash = (hash * ALPHABET_SIZE + tolower(str[i])) % table_size;

    return hash;
}

HashTableEntry *create_table() {
    HashTableEntry *table = (HashTableEntry *)calloc(TABLE_SIZE, sizeof(HashTableEntry));

    if (!table) {
        perror("Calloc failed");
        exit(EXIT_FAILURE);
    }

    return table;
}

void print_table(HashTableEntry *table) {
    int i;

    for (i = 0; i < TABLE_SIZE; i++) {
        if (table[i].count > 0)
            printf("Position %d: %s occurs %d times\n", i, table[i].key, table[i].count);
    }
}

int main() {
    FILE *fp;
    char ch, seq[20];
    int i;
    HashTableEntry *table;

    fp = fopen("input.txt", "r");
    if (!fp) {
        perror("Couldn't open input file");
        exit(EXIT_FAILURE);
    }

    table = create_table();

    while ((ch = fgetc(fp)) != EOF) {
        if (isalpha(ch)) {
            seq[strlen(seq)] = tolower(ch);
            seq[strlen(seq) + 1] = '\0';
            i = hash_func(seq, TABLE_SIZE);
            table[i].count++;
            strcpy(table[i].key, seq);
        }
    }

    fclose(fp);

    print_table(table);

    free(table);

    return 0;
}