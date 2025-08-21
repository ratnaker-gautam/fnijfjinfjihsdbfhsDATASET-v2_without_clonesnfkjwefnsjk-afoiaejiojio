//Falcon-180B DATASET v1.0 Category: Educational ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    char *key;
    char *value;
} pair;

pair hash_table[MAX_SIZE];

int hash(char *key) {
    int sum = 0;
    int len = strlen(key);
    for (int i = 0; i < len; i++) {
        sum += key[i];
    }
    return sum % MAX_SIZE;
}

void insert(char *key, char *value) {
    int index = hash(key);
    if (hash_table[index].key == NULL) {
        hash_table[index].key = strdup(key);
        hash_table[index].value = strdup(value);
    } else {
        char *temp_value = hash_table[index].value;
        hash_table[index].value = strdup(value);
        free(temp_value);
    }
}

void print_table() {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (hash_table[i].key!= NULL) {
            printf("Key: %s, Value: %s\n", hash_table[i].key, hash_table[i].value);
        }
    }
}

int main() {
    hash_table[0].key = strdup("apple");
    hash_table[0].value = strdup("red");

    insert("banana", "yellow");
    insert("orange", "orange");

    print_table();

    char *value = hash_table[hash("banana")].value;
    printf("Value of banana: %s\n", value);

    free(value);

    return 0;
}