//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct List {
    Node* head;
    Node* tail;
    int size;
} List;

void init_list(List* list) {
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void add_node(List* list, int data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = NULL;

    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        new_node->prev = list->tail;
        list->tail = new_node;
    }

    list->size++;
}

void delete_node(List* list, int data) {
    Node* curr = list->head;
    while (curr!= NULL) {
        if (curr->data == data) {
            if (curr->prev!= NULL) {
                curr->prev->next = curr->next;
            } else {
                list->head = curr->next;
            }

            if (curr->next!= NULL) {
                curr->next->prev = curr->prev;
            } else {
                list->tail = curr->prev;
            }

            free(curr);
            list->size--;
            return;
        }
        curr = curr->next;
    }
}

void traverse_list(List* list) {
    Node* curr = list->head;
    while (curr!= NULL) {
        printf("%d ", curr->data);
        curr = curr->next;
    }
    printf("\n");
}

int main() {
    List list;
    init_list(&list);

    add_node(&list, 1);
    add_node(&list, 2);
    add_node(&list, 3);
    add_node(&list, 4);
    add_node(&list, 5);

    traverse_list(&list);

    delete_node(&list, 3);

    traverse_list(&list);

    return 0;
}