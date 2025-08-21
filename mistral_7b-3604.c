//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define TABLE_SIZE 1024
#define KEY_LENGTH 32
#define HASH_FUNCTION(key) (hash = (hash ^ ((key[0] * 33) ^ (key[1] * 11) ^ (key[2] * 17))) % TABLE_SIZE)

typedef struct {
    char key[KEY_LENGTH];
    void *value;
} entry_t;

entry_t *table;

void init() {
    table = calloc(TABLE_SIZE, sizeof(entry_t));
    if (table == NULL) {
        perror("Error allocating memory for hash table");
        exit(1);
    }
}

size_t hash(char *key) {
    unsigned int hash = 0;
    HASH_FUNCTION(key);
    return hash;
}

void put(char *key, void *value) {
    size_t index = hash(key);

    while (table[index].value != NULL) {
        if (strcmp(table[index].key, key) == 0) {
            table[index].value = value;
            return;
        }
        index = (index + 1) % TABLE_SIZE;
    }

    strcpy(table[index].key, key);
    table[index].value = value;
}

void *get(char *key) {
    size_t index = hash(key);

    do {
        if (strcmp(table[index].key, key) == 0) {
            return table[index].value;
        }
        index = (index + 1) % TABLE_SIZE;
    } while (table[index].value != NULL);

    return NULL;
}

void destroy() {
    free(table);
}

int main() {
    init();

    char key1[KEY_LENGTH] = "apple";
    char key2[KEY_LENGTH] = "banana";
    int value1 = 5;
    int value2 = 10;

    put(key1, &value1);
    put(key2, &value2);

    printf("Retrieved value for key 'apple': %d\n", *(int *)get(key1));
    printf("Retrieved value for key 'banana': %d\n", *(int *)get(key2));

    destroy();

    return 0;
}