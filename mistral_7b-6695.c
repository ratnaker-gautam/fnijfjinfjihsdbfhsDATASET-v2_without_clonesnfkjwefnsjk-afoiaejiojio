//MISTRAL-7B DATASET v1.0 Category: Database Indexing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_RECORDS 1000
#define KEY_LENGTH 20

typedef struct {
    char key[KEY_LENGTH];
    int value;
} Record;

typedef struct Node {
    Record data;
    struct Node *next;
} Node;

typedef struct {
    Node *nodes[256];
    int size;
} Tree;

void initializeTree(Tree *tree) {
    tree->size = 0;
    for (int i = 0; i < 256; i++) {
        tree->nodes[i] = NULL;
    }
}

int hashFunction(char *key) {
    int hash = 0;
    for (int i = 0; i < strlen(key); i++) {
        hash += key[i];
    }
    return hash % 256;
}

void insert(Tree *tree, Record record) {
    int index = hashFunction(record.key);
    Node *newNode = (Node *) malloc(sizeof(Node));
    newNode->data = record;
    newNode->next = tree->nodes[index];
    tree->nodes[index] = newNode;
    tree->size++;
}

void search(Tree *tree, char *key) {
    int index = hashFunction(key);
    Node *current = tree->nodes[index];
    while (current != NULL) {
        if (strcmp(current->data.key, key) == 0) {
            printf("Key '%s' found with value %d.\n", key, current->data.value);
            return;
        }
        current = current->next;
    }
    printf("Key '%s' not found.\n", key);
}

void printTree(Tree *tree) {
    printf("Tree contents:\n");
    for (int i = 0; i < 256; i++) {
        Node *current = tree->nodes[i];
        printf("Index %d: ", i);
        while (current != NULL) {
            printf("(%s, %d) -> ", current->data.key, current->data.value);
            current = current->next;
        }
        printf("NULL\n");
    }
}

int main() {
    Tree indexingSystem;
    initializeTree(&indexingSystem);

    Record records[10] = {{"apple", 1}, {"banana", 2}, {"cherry", 3}, {"date", 4}, {"elderberry", 5}, {"fig", 6}, {"grape", 7}, {"honeydew", 8}, {"kiwi", 9}, {"lemon", 10}};

    for (int i = 0; i < 10; i++) {
        insert(&indexingSystem, records[i]);
    }

    search(&indexingSystem, "fig");
    search(&indexingSystem, "guava");
    printTree(&indexingSystem);

    return 0;
}