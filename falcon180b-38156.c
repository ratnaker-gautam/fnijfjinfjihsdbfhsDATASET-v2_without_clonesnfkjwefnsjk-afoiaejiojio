//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *key;
    int value;
} pair;

pair table[MAX_SIZE];
int size = 0;

void init() {
    for(int i=0; i<MAX_SIZE; i++) {
        table[i].key = NULL;
        table[i].value = -1;
    }
}

int hash(char *key) {
    int sum = 0;
    for(int i=0; i<strlen(key); i++) {
        sum += key[i];
    }
    return sum % MAX_SIZE;
}

void insert(char *key, int value) {
    int index = hash(key);
    pair *pair = &table[index];
    while(pair->key!= NULL && strcmp(pair->key, key)!= 0) {
        pair++;
    }
    if(pair->key == NULL) {
        pair->key = strdup(key);
        pair->value = value;
        size++;
    } else {
        printf("Key already exists!\n");
    }
}

bool search(char *key) {
    int index = hash(key);
    pair *pair = &table[index];
    while(pair->key!= NULL) {
        if(strcmp(pair->key, key) == 0) {
            printf("Value: %d\n", pair->value);
            return true;
        }
        pair++;
    }
    printf("Key not found!\n");
    return false;
}

void delete(char *key) {
    int index = hash(key);
    pair *pair = &table[index];
    while(pair->key!= NULL) {
        if(strcmp(pair->key, key) == 0) {
            free(pair->key);
            pair->key = NULL;
            pair->value = -1;
            size--;
            return;
        }
        pair++;
    }
    printf("Key not found!\n");
}

int main() {
    init();
    insert("apple", 10);
    insert("banana", 20);
    insert("cherry", 30);
    search("apple");
    search("orange");
    delete("banana");
    search("banana");
    return 0;
}