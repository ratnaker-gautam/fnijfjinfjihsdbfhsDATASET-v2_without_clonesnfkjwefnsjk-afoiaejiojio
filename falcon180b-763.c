//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10000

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

int hash(char *key) {
    int sum = 0;
    while (*key) {
        sum += *key;
        key++;
    }
    return sum % MAX_SIZE;
}

void insert(Entry table[], char *key, int value) {
    int index = hash(key);
    int i = 0;
    while (table[index].key!= NULL && strcmp(table[index].key, key)!= 0) {
        index = (index + i) % MAX_SIZE;
        i++;
    }
    table[index].key = strdup(key);
    table[index].value = value;
}

int search(Entry table[], char *key) {
    int index = hash(key);
    int i = 0;
    while (table[index].key!= NULL) {
        if (strcmp(table[index].key, key) == 0) {
            return table[index].value;
        }
        index = (index + i) % MAX_SIZE;
        i++;
    }
    return -1;
}

void delete(Entry table[], char *key) {
    int index = hash(key);
    int i = 0;
    while (table[index].key!= NULL) {
        if (strcmp(table[index].key, key) == 0) {
            free(table[index].key);
            table[index].key = NULL;
            table[index].value = -1;
            return;
        }
        index = (index + i) % MAX_SIZE;
        i++;
    }
}

int main() {
    Entry table[MAX_SIZE];
    initTable(table);

    insert(table, "apple", 1);
    insert(table, "banana", 2);
    insert(table, "cherry", 3);

    int value = search(table, "banana");
    printf("Value of banana: %d\n", value);

    delete(table, "banana");

    value = search(table, "banana");
    printf("Value of banana after deletion: %d\n", value);

    return 0;
}