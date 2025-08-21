//MISTRAL-7B DATASET v1.0 Category: Cryptographic hash function ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define HASH_SIZE 32
#define BLOCK_SIZE 64

typedef struct hash_table {
    unsigned char hash[HASH_SIZE];
    struct hash_table *next;
} HashNode;

HashNode *hash_table = NULL;

void my_hash(unsigned char *data, unsigned char *hash) {
    int i, j;
    for (i = 0; i < HASH_SIZE; i++) {
        hash[i] = 0;
        for (j = 0; j < 8; j++) {
            unsigned char c = data[i * 8 + j];
            for (int k = 0; k < 8; k++) {
                hash[i] ^= c;
                c = (c << 1) | (c >> 7);
            }
        }
    }

    for (i = 0; i < HASH_SIZE / 2; i++) {
        unsigned char t = hash[i];
        hash[i] = hash[i + HASH_SIZE / 2];
        hash[i + HASH_SIZE / 2] = t;
    }
}

unsigned int hash_function(unsigned char *data, int len) {
    HashNode *node = malloc(sizeof(HashNode));
    node->next = hash_table;
    my_hash(data, node->hash);

    unsigned int index = 0;
    for (int i = 0; i < HASH_SIZE; i++) {
        index += node->hash[i];
        index += (i >= 16 && i <= 23) ? (node->hash[i] << 8) : 0;
    }

    index %= BLOCK_SIZE;

    hash_table = node;

    return index;
}

void print_hash(unsigned char *data, int len) {
    unsigned int index = hash_function(data, len);
    printf("Data: %s\n", data);
    printf("Index: %d\n", index);
    printf("Hash: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash_table->hash[i]);
    }
    printf("\n");
}

int main() {
    unsigned char test1[] = "The quick brown fox jumps over the lazy dog";
    unsigned char test2[] = "A secret is something that you keep secret.";
    unsigned char test3[] = "The time is right, and the place is just.";

    print_hash(test1, strlen(test1));
    print_hash(test2, strlen(test2));
    print_hash(test3, strlen(test3));

    return 0;
}