//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    struct node* next;
} node;

typedef struct {
    int size;
    node* head;
} linkedlist;

linkedlist* createLinkedList() {
    linkedlist* list = (linkedlist*) malloc(sizeof(linkedlist));
    list->size = 0;
    list->head = NULL;
    return list;
}

void addNode(linkedlist* list, int data) {
    node* newNode = (node*) malloc(sizeof(node));
    newNode->data = data;
    newNode->next = NULL;

    if (list->size == 0) {
        list->head = newNode;
    } else {
        node* temp = list->head;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    list->size++;
}

void printLinkedList(linkedlist* list) {
    node* temp = list->head;
    printf("Linked List: ");
    while (temp!= NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void deleteNode(linkedlist* list, int data) {
    node* prev = NULL;
    node* curr = list->head;

    while (curr!= NULL) {
        if (curr->data == data) {
            if (prev == NULL) {
                list->head = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            list->size--;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

int main() {
    linkedlist* list = createLinkedList();

    addNode(list, 10);
    addNode(list, 20);
    addNode(list, 30);
    addNode(list, 40);
    addNode(list, 50);

    printLinkedList(list);

    deleteNode(list, 20);

    printLinkedList(list);

    deleteNode(list, 30);

    printLinkedList(list);

    deleteNode(list, 10);

    printLinkedList(list);

    deleteNode(list, 40);

    printLinkedList(list);

    deleteNode(list, 50);

    printLinkedList(list);

    free(list);

    return 0;
}