//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SIZE 1000000

typedef struct {
    char *key;
    int value;
} Entry;

Entry *table;
int table_size;

void init(int size) {
    table = calloc(size, sizeof(Entry));
    table_size = size;
}

void destroy() {
    free(table);
}

int hash(char *key) {
    int sum = 0;
    int len = strlen(key);
    for (int i = 0; i < len; i++) {
        sum += key[i];
    }
    return sum % table_size;
}

bool insert(char *key, int value) {
    int index = hash(key);
    while (table[index].key!= NULL) {
        if (strcmp(table[index].key, key) == 0) {
            table[index].value = value;
            return false;
        }
        index = (index + 1) % table_size;
    }
    table[index].key = strdup(key);
    table[index].value = value;
    return true;
}

int search(char *key) {
    int index = hash(key);
    while (table[index].key!= NULL) {
        if (strcmp(table[index].key, key) == 0) {
            return table[index].value;
        }
        index = (index + 1) % table_size;
    }
    return -1;
}

int main() {
    int size = MAX_SIZE;
    init(size);

    for (int i = 0; i < size; i++) {
        char key[10] = {0};
        sprintf(key, "key%d", i);
        insert(key, i * 2);
    }

    for (int i = 0; i < size; i++) {
        char key[10] = {0};
        sprintf(key, "key%d", i);
        int value = search(key);
        if (value == -1) {
            printf("Key %s not found\n", key);
        } else {
            printf("Value for key %s: %d\n", key, value);
        }
    }

    destroy();
    return 0;
}