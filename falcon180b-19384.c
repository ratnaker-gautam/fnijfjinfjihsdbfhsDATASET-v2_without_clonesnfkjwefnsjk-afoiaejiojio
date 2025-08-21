//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char *key;
    int value;
} Entry;

void initTable(Entry table[]) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        table[i].key = NULL;
        table[i].value = -1;
    }
}

int hash(char *key, int tableSize) {
    int sum = 0;
    while (*key) {
        sum += *key;
        key++;
    }
    return sum % tableSize;
}

void insert(Entry table[], char *key, int value) {
    int index = hash(key, MAX_SIZE);
    while (table[index].key!= NULL && strcmp(table[index].key, key)!= 0) {
        index = (index + 1) % MAX_SIZE;
    }
    table[index].key = strdup(key);
    table[index].value = value;
}

int search(Entry table[], char *key) {
    int index = hash(key, MAX_SIZE);
    while (table[index].key!= NULL) {
        if (strcmp(table[index].key, key) == 0) {
            return table[index].value;
        }
        index = (index + 1) % MAX_SIZE;
    }
    return -1;
}

int main() {
    Entry table[MAX_SIZE];
    initTable(table);

    insert(table, "apple", 1);
    insert(table, "banana", 2);
    insert(table, "cherry", 3);

    int value = search(table, "banana");
    if (value == -1) {
        printf("Not found\n");
    } else {
        printf("Found: %d\n", value);
    }

    return 0;
}