//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 1000003

typedef struct {
    unsigned long long count;
    char nucleotide;
} hash_entry_t;

unsigned long long hash_func(const char *str, size_t len) {
    unsigned long long hash = 5381;
    for (size_t i = 0; i < len; ++i) {
        hash += (hash << 5) + hash + (unsigned char)str[i];
    }
    return hash % TABLE_SIZE;
}

void create_hash_table(hash_entry_t *table) {
    for (unsigned long long i = 0; i < TABLE_SIZE; ++i) {
        table[i].count = 0;
    }
}

void insert_nucleotide(hash_entry_t *table, const char nucleotide) {
    ++table[nucleotide].count;
}

void print_hash_table(const hash_entry_t *table) {
    for (unsigned long long i = 0; i < TABLE_SIZE; ++i) {
        if (table[i].count > 0) {
            printf("%c: %llu\n", table[i].nucleotide, table[i].count);
        }
    }
}

int main() {
    char sequence[100000];
    hash_entry_t hash_table[TABLE_SIZE];

    printf("Enter the genome sequence (max 100000 characters): ");
    fgets(sequence, sizeof(sequence), stdin);
    sequence[strcspn(sequence, "\n")] = '\0';

    create_hash_table(hash_table);

    for (size_t i = 0; i < strlen(sequence); ++i) {
        insert_nucleotide(hash_table, tolower(sequence[i]));
    }

    print_hash_table(hash_table);

    return 0;
}