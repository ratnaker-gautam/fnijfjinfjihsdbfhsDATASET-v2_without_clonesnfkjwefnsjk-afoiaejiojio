//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_INDEX_LENGTH 500
#define MAX_NUM_INDEXES 100
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    int value_length;
} KeyValuePair;

typedef struct {
    char index_name[MAX_INDEX_LENGTH];
    int num_keys;
    KeyValuePair keys[MAX_NUM_KEYS];
} Index;

int num_indexes = 0;
Index indexes[MAX_NUM_INDEXES];

void add_index(char* index_name, int num_keys, KeyValuePair keys[]) {
    if (num_indexes >= MAX_NUM_INDEXES) {
        printf("Error: Maximum number of indexes reached.\n");
        exit(1);
    }
    strcpy(indexes[num_indexes].index_name, index_name);
    indexes[num_indexes].num_keys = num_keys;
    for (int i = 0; i < num_keys; i++) {
        strcpy(indexes[num_indexes].keys[i].key, keys[i].key);
        indexes[num_indexes].keys[i].value_length = keys[i].value_length;
        strcpy(indexes[num_indexes].keys[i].value, keys[i].value);
    }
    num_indexes++;
}

void search_index(char* index_name, char* key) {
    for (int i = 0; i < num_indexes; i++) {
        if (strcmp(indexes[i].index_name, index_name) == 0) {
            for (int j = 0; j < indexes[i].num_keys; j++) {
                if (strcmp(indexes[i].keys[j].key, key) == 0) {
                    printf("Value: %s\n", indexes[i].keys[j].value);
                    return;
                }
            }
        }
    }
    printf("Key not found.\n");
}

int main() {
    add_index("index1", 2, (KeyValuePair[]){{"key1", "value1", 6}, {"key2", "value2", 5}});
    add_index("index2", 1, (KeyValuePair[]){{"key3", "value3", 4}});
    search_index("index1", "key1");
    search_index("index2", "key2");
    return 0;
}