//MISTRAL-7B DATASET v1.0 Category: Database Indexing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define KEY_LENGTH 20
#define TABLE_SIZE (1 + (MAX_RECORDS * sizeof(Record)))

typedef struct {
    char key[KEY_LENGTH];
    int value;
} Record;

typedef struct Node {
    Record record;
    struct Node *next;
} Node;

Node *head[256];

int hash(char *key) {
    int hash = 0;
    for (int i = 0; i < KEY_LENGTH; i++) {
        hash += key[i];
    }
    return hash % 256;
}

void createIndex(Record record) {
    int hashValue = hash(record.key);
    Node *newNode = (Node *) malloc(sizeof(Node));
    newNode->record = record;
    newNode->next = head[hashValue];
    head[hashValue] = newNode;
}

void searchIndex(char *key) {
    int hashValue = hash(key);
    Node *currentNode = head[hashValue];
    while (currentNode != NULL) {
        if (strcmp(currentNode->record.key, key) == 0) {
            printf("Record with key %s and value %d found.\n", key, currentNode->record.value);
            return;
        }
        currentNode = currentNode->next;
    }
    printf("Record not found.\n");
}

int main() {
    Record records[MAX_RECORDS];

    // Add some records to the database
    for (int i = 0; i < 10; i++) {
        strcpy(records[i].key, "Record");
        records[i].value = i + 1;
        createIndex(records[i]);
    }

    // Search for some records
    searchIndex("Record1");
    searchIndex("Record5");
    searchIndex("Record10");

    return 0;
}