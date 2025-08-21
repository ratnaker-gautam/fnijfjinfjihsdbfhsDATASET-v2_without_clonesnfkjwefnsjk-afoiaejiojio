//Gemma-7B DATASET v1.0 Category: Database Indexing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INDEX_SIZE 10

typedef struct Node {
    char data[20];
    struct Node* next;
} Node;

struct Index {
    Node** buckets;
    int size;
    int bucket_size;
    int (*compare)(char*, char*);
    void (*insert)(char*);
    void (*delete)(char*);
};

void insert(struct Index* index, char data) {
    int bucket_index = index->compare(&data, index->buckets[0]) / index->bucket_size;
    Node* new_node = malloc(sizeof(Node));
    strcpy(new_node->data, &data);
    new_node->next = index->buckets[bucket_index];
    index->buckets[bucket_index] = new_node;
}

void delete(struct Index* index, char data) {
    int bucket_index = index->compare(&data, index->buckets[0]) / index->bucket_size;
    Node* previous_node = NULL;
    Node* current_node = index->buckets[bucket_index];

    while (current_node && strcmp(current_node->data, data) != 0) {
        previous_node = current_node;
        current_node = current_node->next;
    }

    if (previous_node) {
        previous_node->next = current_node->next;
        free(current_node);
    } else {
        index->buckets[bucket_index] = current_node->next;
        free(current_node);
    }
}

int main() {
    struct Index* index = malloc(sizeof(struct Index));
    index->buckets = malloc(MAX_INDEX_SIZE * sizeof(Node*));
    index->size = 0;
    index->bucket_size = 10;
    index->compare = strcmp;
    index->insert = insert;
    index->delete = delete;

    insert(index, "a");
    insert(index, "b");
    insert(index, "c");
    insert(index, "d");
    insert(index, "e");

    delete(index, "c");

    for (int i = 0; i < index->size; i++) {
        printf("%s ", index->buckets[i]->data);
    }

    printf("\n");

    return 0;
}