//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *key;
    int value;
} Entry;

void initTable(Entry table[]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        table[i].key = NULL;
        table[i].value = -1;
    }
}

int hash(char *key) {
    int sum = 0;
    for (int i = 0; i < strlen(key); i++) {
        sum += key[i];
    }
    return sum % MAX_SIZE;
}

void insert(Entry table[], char *key, int value) {
    int index = hash(key);
    while (table[index].key!= NULL && strcmp(table[index].key, key)!= 0) {
        index = (index + 1) % MAX_SIZE;
    }
    table[index].key = key;
    table[index].value = value;
}

int search(Entry table[], char *key) {
    int index = hash(key);
    while (table[index].key!= NULL && strcmp(table[index].key, key)!= 0) {
        index = (index + 1) % MAX_SIZE;
    }
    if (table[index].key == NULL) {
        return -1;
    } else {
        return table[index].value;
    }
}

int main() {
    Entry table[MAX_SIZE];
    initTable(table);

    insert(table, "apple", 1);
    insert(table, "banana", 2);
    insert(table, "cherry", 3);

    int result1 = search(table, "apple");
    if (result1 == -1) {
        printf("Element not found.\n");
    } else {
        printf("Element found: %d\n", result1);
    }

    int result2 = search(table, "orange");
    if (result2 == -1) {
        printf("Element not found.\n");
    } else {
        printf("Element found: %d\n", result2);
    }

    return 0;
}