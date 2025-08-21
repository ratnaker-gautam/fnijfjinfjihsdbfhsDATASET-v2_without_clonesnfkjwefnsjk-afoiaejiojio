//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ALPHABET_SIZE 4
#define HASH_TABLE_SIZE 1000003

typedef struct {
    char key;
    int count;
} HashNode;

HashNode* hash_table = NULL;

void init_hash_table() {
    int i;
    hash_table = calloc(HASH_TABLE_SIZE, sizeof(HashNode));
}

unsigned long long hash(char key) {
    unsigned long long hash = 0;
    for (int i = 0; i < 10; i++) {
        hash = ((hash << 5) + hash) + key;
    }
    return hash % HASH_TABLE_SIZE;
}

void insert(char key) {
    unsigned long long index = hash(key);
    if (hash_table[index].key == '\0') {
        hash_table[index].key = key;
        hash_table[index].count = 1;
    } else {
        hash_table[index].count++;
    }
}

void print_hash_table() {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (hash_table[i].key != '\0') {
            printf("%c: %d\n", hash_table[i].key, hash_table[i].count);
        }
    }
}

void random_sequence_generator(int length) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        int random_number = rand() % ALPHABET_SIZE;
        char nucleotide = (random_number == 0) ? 'A' :
                         (random_number == 1) ? 'C' :
                         (random_number == 2) ? 'G' : 'T';
        printf("%c", nucleotide);
        insert(nucleotide);
    }
    printf("\n");
}

int main() {
    init_hash_table();
    int genome_length = 1000;
    random_sequence_generator(genome_length);
    print_hash_table();

    free(hash_table);
    return 0;
}