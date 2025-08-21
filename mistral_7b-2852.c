//MISTRAL-7B DATASET v1.0 Category: Database Indexing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define KEY_LENGTH 32
#define TABLE_SIZE 1024

typedef struct {
    char key[KEY_LENGTH];
    int value;
} Record;

typedef struct Node {
    Record data;
    struct Node *next;
} Node;

Node *hash_table[TABLE_SIZE];

int hash_func(char *key) {
    int hash = 0;
    for (int i = 0; i < KEY_LENGTH; i++) {
        hash += key[i];
    }
    return hash % TABLE_SIZE;
}

void insert(char *key, int value) {
    int index = hash_func(key);
    Node *new_node = (Node *)malloc(sizeof(Node));
    strcpy(new_node->data.key, key);
    new_node->data.value = value;
    new_node->next = hash_table[index];
    hash_table[index] = new_node;
}

int search(char *key) {
    int index = hash_func(key);
    Node *current = hash_table[index];
    while (current != NULL) {
        if (strcmp(current->data.key, key) == 0) {
            return current->data.value;
        }
        current = current->next;
    }
    return -1;
}

int main() {
    char keys[MAX_RECORDS][KEY_LENGTH];
    int values[MAX_RECORDS];

    // Initialize hash table
    for (int i = 0; i < TABLE_SIZE; i++) {
        hash_table[i] = NULL;
    }

    // Add records to database
    strcpy(keys[0], "SURVIVOR123");
    values[0] = 42;
    insert(keys[0], values[0]);

    strcpy(keys[1], "MUTANT111");
    values[1] = 666;
    insert(keys[1], values[1]);

    strcpy(keys[2], "SURVIVOR456");
    values[2] = 27;
    insert(keys[2], values[2]);

    // Search for records
    printf("Value for key SURVIVOR123: %d\n", search(keys[0]));
    printf("Value for key MUTANT111: %d\n", search(keys[1]));
    printf("Value for key SURVIVOR456: %d\n", search(keys[2]));

    // Cleanup
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node *current = hash_table[i];
        while (current != NULL) {
            Node *next = current->next;
            free(current);
            current = next;
        }
    }

    return 0;
}