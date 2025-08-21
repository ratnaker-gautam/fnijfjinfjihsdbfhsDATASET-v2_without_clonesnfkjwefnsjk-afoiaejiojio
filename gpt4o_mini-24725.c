//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char data[100];
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
    int size;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
    list->size = 0;
}

Node* createNode(const char* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->data, data, sizeof(newNode->data));
    newNode->next = NULL;
    return newNode;
}

void insertAtEnd(LinkedList* list, const char* data) {
    Node* newNode = createNode(data);
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    list->size++;
}

void insertAtBeginning(LinkedList* list, const char* data) {
    Node* newNode = createNode(data);
    newNode->next = list->head;
    list->head = newNode;
    list->size++;
}

void displayList(const LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%s -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

void deleteNode(LinkedList* list, const char* data) {
    if (list->head == NULL) return;

    if (strcmp(list->head->data, data) == 0) {
        Node* temp = list->head;
        list->head = list->head->next;
        free(temp);
        list->size--;
        return;
    }

    Node* current = list->head;
    while (current->next != NULL && strcmp(current->next->data, data) != 0) {
        current = current->next;
    }

    if (current->next != NULL) {
        Node* temp = current->next;
        current->next = current->next->next;
        free(temp);
        list->size--;
    } else {
        printf("Node with data '%s' not found.\n", data);
    }
}

void freeList(LinkedList* list) {
    Node* current = list->head;
    Node* nextNode;
    
    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }
    list->head = NULL;
    list->size = 0;
}

int main() {
    LinkedList list;
    initList(&list);

    insertAtEnd(&list, "Node 1");
    insertAtEnd(&list, "Node 2");
    insertAtBeginning(&list, "Node 0");
    displayList(&list);

    printf("Deleting Node 1...\n");
    deleteNode(&list, "Node 1");
    displayList(&list);

    printf("Deleting Node 0...\n");
    deleteNode(&list, "Node 0");
    displayList(&list);

    printf("Deleting Node 3 (not present)...\n");
    deleteNode(&list, "Node 3");

    printf("Final state of the list:\n");
    displayList(&list);

    freeList(&list);
    return 0;
}