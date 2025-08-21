//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LEN 50
#define MAX_VALUE_LEN 200
#define MAX_INDEX_LEN 100
#define MAX_INDEX_KEYS 10
#define MAX_INDEX_VALUES 100

// Node structure for indexing
typedef struct node {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Node;

// Indexing structure
typedef struct index {
    Node *keys[MAX_INDEX_KEYS];
    char values[MAX_INDEX_VALUES][MAX_VALUE_LEN];
    int num_keys;
} Index;

// Function to initialize an index
void init_index(Index *index) {
    index->num_keys = 0;
}

// Function to add a key-value pair to the index
void add_to_index(Index *index, char *key, char *value) {
    Node *node = (Node*)malloc(sizeof(Node));
    strcpy(node->key, key);
    strcpy(node->value, value);
    index->keys[index->num_keys++] = node;
}

// Function to search for a key in the index
int search_index(Index *index, char *key) {
    for (int i = 0; i < index->num_keys; i++) {
        if (strcmp(index->keys[i]->key, key) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the index
void print_index(Index *index) {
    printf("Index:\n");
    for (int i = 0; i < index->num_keys; i++) {
        printf("%s -> %s\n", index->keys[i]->key, index->keys[i]->value);
    }
}

// Main function
int main() {
    Index index;
    init_index(&index);
    add_to_index(&index, "apple", "fruit");
    add_to_index(&index, "banana", "fruit");
    add_to_index(&index, "cherry", "fruit");
    add_to_index(&index, "date", "fruit");
    add_to_index(&index, "eggplant", "vegetable");
    add_to_index(&index, "fig", "fruit");
    add_to_index(&index, "grape", "fruit");
    add_to_index(&index, "honeydew", "fruit");
    add_to_index(&index, "kiwi", "fruit");
    print_index(&index);
    int index_key = search_index(&index, "eggplant");
    if (index_key!= -1) {
        printf("The value for 'eggplant' is '%s'\n", index.keys[index_key]->value);
    } else {
        printf("No value found for 'eggplant'\n");
    }
    return 0;
}