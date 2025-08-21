//MISTRAL-7B DATASET v1.0 Category: Database Indexing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define KEY_LENGTH 20
#define RECORD_SIZE 50

typedef struct {
    char key[KEY_LENGTH];
    char data[RECORD_SIZE];
} Record;

typedef struct Node {
    Record record;
    struct Node* next;
} Node;

Node* createNode(Record r) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->record = r;
    newNode->next = NULL;
    return newNode;
}

void insert(Node** head, Record r) {
    Node* newNode = createNode(r);
    if (*head == NULL) {
        *head = newNode;
    } else {
        Node* current = *head;
        while (current->next != NULL && strcmp(current->record.key, r.key) < 0) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
}

Node* find(Node* head, char* key) {
    Node* current = head;
    while (current != NULL) {
        if (strcmp(current->record.key, key) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void printRecord(Record r) {
    printf("Key: %s, Data: %s\n", r.key, r.data);
}

void printList(Node* head) {
    Node* current = head;
    while (current != NULL) {
        printRecord(current->record);
        current = current->next;
    }
}

int main() {
    Node* head = NULL;
    Record newRecord;

    strcpy(newRecord.key, "apple");
    strcpy(newRecord.data, "Red fruit");
    insert(&head, newRecord);

    strcpy(newRecord.key, "banana");
    strcpy(newRecord.data, "Yellow fruit");
    insert(&head, newRecord);

    strcpy(newRecord.key, "cherry");
    strcpy(newRecord.data, "Small red fruit");
    insert(&head, newRecord);

    strcpy(newRecord.key, "date");
    strcpy(newRecord.data, "Long brown fruit");
    insert(&head, newRecord);

    strcpy(newRecord.key, "fig");
    strcpy(newRecord.data, "Purple fig");
    insert(&head, newRecord);

    printf("All records:\n");
    printList(head);

    Node* found = find(head, "cherry");
    if (found != NULL) {
        printf("\nFound record with key 'cherry':\n");
        printRecord(found->record);
    } else {
        printf("\nRecord with key 'cherry' not found.\n");
    }

    return 0;
}