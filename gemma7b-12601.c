//Gemma-7B DATASET v1.0 Category: Database Indexing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INDEX_SIZE 1024

typedef struct Node {
    char **data;
    struct Node *next;
} Node;

struct Index {
    Node **buckets;
    int size;
    int (*compare)(char *, char *);
    void (*insert)(char **);
    void (*delete)(char **);
};

void index_init(struct Index *index, int size, int (*compare)(char *, char *), void (*insert)(char **), void (*delete)(char **)) {
    index->buckets = malloc(size * sizeof(Node *));
    index->size = size;
    index->compare = compare;
    index->insert = insert;
    index->delete = delete;
}

void insert_into_index(struct Index *index, char **data) {
    int hash = index->compare(data[0], data[1]);
    Node *node = malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;

    if (index->buckets[hash] == NULL) {
        index->buckets[hash] = node;
    } else {
        Node *tail = index->buckets[hash];
        tail->next = node;
    }
}

void delete_from_index(struct Index *index, char **data) {
    int hash = index->compare(data[0], data[1]);
    Node *node = index->buckets[hash];

    if (node == NULL) {
        return;
    }

    if (node->next == NULL) {
        free(index->buckets[hash]);
        index->buckets[hash] = NULL;
    } else {
        Node *prev = NULL;
        Node *curr = node;

        while (curr) {
            if (strcmp(curr->data, data) == 0) {
                prev = curr;
                curr = curr->next;
            }
        }

        if (prev) {
            prev->next = curr;
            free(node);
        }
    }
}

int main() {
    struct Index *index = malloc(sizeof(struct Index));
    index_init(index, MAX_INDEX_SIZE, strcmp, insert_into_index, delete_from_index);

    char **data = malloc(sizeof(char *) * 3);
    data[0] = "a";
    data[1] = "b";
    data[2] = "c";

    insert_into_index(index, data);

    data = malloc(sizeof(char *) * 2);
    data[0] = "a";
    data[1] = "e";

    insert_into_index(index, data);

    delete_from_index(index, data);

    for (int i = 0; i < index->size; i++) {
        Node *node = index->buckets[i];

        while (node) {
            printf("%s ", node->data[0]);
            printf("%s ", node->data[1]);
            printf("\n");
        }
    }

    free(index);
    free(data);

    return 0;
}