//GEMINI-pro DATASET v1.0 Category: Educational ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct LinkedList {
    Node *head;
    Node *tail;
    int size;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList *list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void insertFirst(LinkedList *list, int data) {
    Node *node = (Node*)malloc(sizeof(Node));
    node->data = data;
    node->next = list->head;
    list->head = node;
    if (list->tail == NULL) {
        list->tail = node;
    }
    list->size++;
}

void insertLast(LinkedList *list, int data) {
    Node *node = (Node*)malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    if (list->tail == NULL) {
        list->head = node;
        list->tail = node;
    } else {
        list->tail->next = node;
        list->tail = node;
    }
    list->size++;
}

void insertAt(LinkedList *list, int index, int data) {
    if (index == 0) {
        insertFirst(list, data);
    } else if (index == list->size) {
        insertLast(list, data);
    } else {
        Node *node = (Node*)malloc(sizeof(Node));
        node->data = data;
        Node *current = list->head;
        for (int i = 0; i < index - 1; i++) {
            current = current->next;
        }
        node->next = current->next;
        current->next = node;
        list->size++;
    }
}

int deleteFirst(LinkedList *list) {
    if (list->head == NULL) {
        return -1;
    }
    Node *node = list->head;
    int data = node->data;
    list->head = node->next;
    if (list->head == NULL) {
        list->tail = NULL;
    }
    free(node);
    list->size--;
    return data;
}

int deleteLast(LinkedList *list) {
    if (list->tail == NULL) {
        return -1;
    }
    Node *node = list->tail;
    int data = node->data;
    if (list->head == list->tail) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        Node *current = list->head;
        while (current->next != list->tail) {
            current = current->next;
        }
        current->next = NULL;
        list->tail = current;
    }
    free(node);
    list->size--;
    return data;
}

int deleteAt(LinkedList *list, int index) {
    if (index == 0) {
        return deleteFirst(list);
    } else if (index == list->size - 1) {
        return deleteLast(list);
    } else {
        Node *node = list->head;
        for (int i = 0; i < index - 1; i++) {
            node = node->next;
        }
        Node *deletedNode = node->next;
        int data = deletedNode->data;
        node->next = deletedNode->next;
        free(deletedNode);
        list->size--;
        return data;
    }
}

int get(LinkedList *list, int index) {
    if (index < 0 || index >= list->size) {
        return -1;
    }
    Node *node = list->head;
    for (int i = 0; i < index; i++) {
        node = node->next;
    }
    return node->data;
}

void printLinkedList(LinkedList *list) {
    Node *node = list->head;
    while (node != NULL) {
        printf("%d ", node->data);
        node = node->next;
    }
    printf("\n");
}

int main() {
    LinkedList *list = createLinkedList();
    insertFirst(list, 1);
    insertFirst(list, 2);
    insertLast(list, 3);
    insertAt(list, 1, 4);
    printLinkedList(list); // Output: 2 1 4 3
    deleteFirst(list);
    deleteLast(list);
    deleteAt(list, 1);
    printLinkedList(list); // Output: 4
    return 0;
}