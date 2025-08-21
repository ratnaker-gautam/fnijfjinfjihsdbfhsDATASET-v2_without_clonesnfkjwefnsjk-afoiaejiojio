//Gemma-7B DATASET v1.0 Category: Database Indexing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INDEX_SIZE 100
#define MAX_DATA_SIZE 1000

typedef struct IndexNode {
    char key[MAX_INDEX_SIZE];
    struct IndexNode* next;
} IndexNode;

typedef struct DataNode {
    char data[MAX_DATA_SIZE];
    struct DataNode* next;
} DataNode;

IndexNode* InsertIndexNode(IndexNode* head, char key) {
    IndexNode* newNode = malloc(sizeof(IndexNode));
    newNode->key[0] = key;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        IndexNode* current = head;
        IndexNode* previous = NULL;
        while (current) {
            if (strcmp(newNode->key, current->key) < 0) {
                previous = current;
                current = current->next;
            } else {
                break;
            }
        }
        if (previous) {
            previous->next = newNode;
        } else {
            head = newNode;
        }
    }

    return head;
}

DataNode* InsertDataNode(DataNode* head, char* data) {
    DataNode* newNode = malloc(sizeof(DataNode));
    strcpy(newNode->data, data);
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        DataNode* current = head;
        DataNode* previous = NULL;
        while (current) {
            if (strcmp(newNode->data, current->data) < 0) {
                previous = current;
                current = current->next;
            } else {
                break;
            }
        }
        if (previous) {
            previous->next = newNode;
        } else {
            head = newNode;
        }
    }

    return head;
}

void SearchIndex(IndexNode* head, char key) {
    IndexNode* current = head;
    while (current) {
        if (strcmp(key, current->key) == 0) {
            printf("Data for key %s: ", key);
            SearchData(current->next);
            break;
        } else if (strcmp(key, current->key) > 0) {
            current = current->next;
        }
    }

    printf("Key not found.\n");
}

void SearchData(DataNode* head) {
    DataNode* current = head;
    while (current) {
        printf("%s ", current->data);
        current = current->next;
    }

    printf("\n");
}

int main() {
    IndexNode* indexHead = NULL;
    DataNode* dataHead = NULL;

    InsertIndexNode(indexHead, "a");
    InsertIndexNode(indexHead, "b");
    InsertIndexNode(indexHead, "c");
    InsertIndexNode(indexHead, "d");

    InsertDataNode(dataHead, "abc");
    InsertDataNode(dataHead, "bcd");
    InsertDataNode(dataHead, "cde");

    SearchIndex(indexHead, "b");
    SearchData(dataHead);

    return 0;
}