//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 50
#define HASH_FUNCTION(key) (hash(key) % MAX_ENTRIES)

typedef struct {
    char key[MAX_ENTRY_LENGTH];
    char value[MAX_ENTRY_LENGTH];
} Entry;

int hash(char* key) {
    int hash = 0;
    while (*key) {
        hash += *key;
        key++;
    }
    return hash;
}

void insert(Entry* table, char* key, char* value) {
    int index = HASH_FUNCTION(key);
    while (table[index].key[0]!= '\0') {
        index = (index + 1) % MAX_ENTRIES;
    }
    strcpy(table[index].key, key);
    strcpy(table[index].value, value);
}

char* search(Entry* table, char* key) {
    int index = HASH_FUNCTION(key);
    while (table[index].key[0]!= '\0') {
        if (strcmp(table[index].key, key) == 0) {
            return table[index].value;
        }
        index = (index + 1) % MAX_ENTRIES;
    }
    return NULL;
}

int main() {
    Entry table[MAX_ENTRIES];
    memset(table, 0, sizeof(table));

    insert(table, "apple", "fruit");
    insert(table, "banana", "fruit");
    insert(table, "carrot", "vegetable");
    insert(table, "durian", "fruit");
    insert(table, "eggplant", "vegetable");

    char* result = search(table, "banana");
    if (result!= NULL) {
        printf("banana: %s\n", result);
    } else {
        printf("banana not found\n");
    }

    result = search(table, "carrot");
    if (result!= NULL) {
        printf("carrot: %s\n", result);
    } else {
        printf("carrot not found\n");
    }

    return 0;
}