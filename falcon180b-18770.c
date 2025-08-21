//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *key;
    int value;
} Entry;

Entry table[MAX_SIZE];
int count;

void initTable() {
    count = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        table[i].key = NULL;
        table[i].value = 0;
    }
}

int hash(char *key) {
    int sum = 0;
    for (int i = 0; i < strlen(key); i++) {
        sum += key[i];
    }
    return sum % MAX_SIZE;
}

void insert(char *key, int value) {
    int index = hash(key);
    while (table[index].key!= NULL) {
        if (strcmp(table[index].key, key) == 0) {
            table[index].value = value;
            return;
        }
        index = (index + 1) % MAX_SIZE;
    }
    table[index].key = strdup(key);
    table[index].value = value;
    count++;
}

int search(char *key) {
    int index = hash(key);
    while (table[index].key!= NULL) {
        if (strcmp(table[index].key, key) == 0) {
            return table[index].value;
        }
        index = (index + 1) % MAX_SIZE;
    }
    return -1;
}

int main() {
    initTable();
    insert("apple", 10);
    insert("banana", 20);
    insert("orange", 30);

    int value = search("apple");
    printf("Value of apple: %d\n", value);

    value = search("banana");
    printf("Value of banana: %d\n", value);

    value = search("orange");
    printf("Value of orange: %d\n", value);

    value = search("grape");
    printf("Value of grape: %d\n", value);

    return 0;
}