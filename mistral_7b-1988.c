//MISTRAL-7B DATASET v1.0 Category: Cryptographic hash function ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define HASH_SIZE 32

typedef struct HashTable {
    unsigned char hash[HASH_SIZE];
    char key[256];
    struct HashTable *next;
} HashTable;

HashTable *hash_table = NULL;

void string_to_hash(unsigned char hash[], const char *str, int len) {
    for (int i = 0; i < len; ++i) {
        hash[i] = toupper((unsigned char)str[i]);
        int index = hash[i] % HASH_SIZE;
        HashTable *table = &hash_table[index];
        bool found = false;

        for (HashTable *current = table; current != NULL; current = current->next) {
            if (strcmp(current->key, str) == 0) {
                found = true;
                break;
            }
        }

        if (!found) {
            strcpy(table->key, str);
            table->next = malloc(sizeof(HashTable));
            table = table->next;
            table->next = NULL;
            memcpy(table->hash, hash, HASH_SIZE);
        }
    }
}

void hash(const char *input, int len) {
    unsigned char hash[HASH_SIZE] = {0};
    string_to_hash(hash, input, len);

    printf("Input: %s\n", input);
    printf("Hash:  ");
    for (int i = 0; i < HASH_SIZE; ++i) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    char *message1 = "But soft! What light through yonder window breaks? It is the east, and Juliet is the sun.";
    char *message2 = "It is the east, and Juliet is the sun.";

    int len1 = strlen(message1);
    int len2 = strlen(message2);

    hash(message1, len1);
    hash(message2, len2);

    return 0;
}