//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char *key;
    int value;
} Record;

void createTable(Record table[], int size) {
    for (int i = 0; i < size; i++) {
        table[i].key = malloc(MAX_SIZE * sizeof(char));
        table[i].value = -1;
    }
}

void insertRecord(Record table[], char *key, int value) {
    int index = hash(key);
    while (table[index].value!= -1) {
        index = (index + 1) % MAX_SIZE;
    }
    table[index].key = strcpy(table[index].key, key);
    table[index].value = value;
}

int searchRecord(Record table[], char *key) {
    int index = hash(key);
    while (table[index].value!= -1 && strcmp(table[index].key, key)!= 0) {
        index = (index + 1) % MAX_SIZE;
    }
    if (table[index].value == -1) {
        return -1;
    } else {
        return table[index].value;
    }
}

int hash(char *key) {
    int sum = 0;
    for (int i = 0; i < strlen(key); i++) {
        sum += key[i];
    }
    return sum % MAX_SIZE;
}

int main() {
    Record table[MAX_SIZE];
    createTable(table, MAX_SIZE);

    insertRecord(table, "apple", 1);
    insertRecord(table, "banana", 2);
    insertRecord(table, "cherry", 3);

    int result1 = searchRecord(table, "apple");
    int result2 = searchRecord(table, "orange");
    int result3 = searchRecord(table, "cherry");

    printf("Result 1: %d\n", result1);
    printf("Result 2: %d\n", result2);
    printf("Result 3: %d\n", result3);

    return 0;
}