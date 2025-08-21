//Falcon-180B DATASET v1.0 Category: Memory management ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// define a structure for a node in a linked list
typedef struct node {
    int data;
    struct node* next;
} Node;

// define a structure for the linked list
typedef struct linked_list {
    Node* head;
    int size;
} LinkedList;

LinkedList* create_linked_list() {
    LinkedList* list = (LinkedList*) malloc(sizeof(LinkedList));
    list->head = NULL;
    list->size = 0;
    return list;
}

void add_node(LinkedList* list, int data) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    if (list->head == NULL) {
        list->head = new_node;
    } else {
        Node* current = list->head;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
    list->size++;
}

void delete_node(LinkedList* list, int data) {
    if (list->head == NULL) {
        printf("List is empty.\n");
        return;
    }
    if (list->head->data == data) {
        Node* temp = list->head;
        list->head = list->head->next;
        free(temp);
        list->size--;
        return;
    }
    Node* current = list->head;
    while (current->next!= NULL && current->next->data!= data) {
        current = current->next;
    }
    if (current->next == NULL) {
        printf("Node not found.\n");
    } else {
        Node* temp = current->next;
        current->next = temp->next;
        free(temp);
        list->size--;
    }
}

void print_list(LinkedList* list) {
    if (list->head == NULL) {
        printf("List is empty.\n");
        return;
    }
    Node* current = list->head;
    while (current!= NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    LinkedList* list = create_linked_list();
    add_node(list, 1);
    add_node(list, 2);
    add_node(list, 3);
    print_list(list);
    delete_node(list, 2);
    print_list(list);
    delete_node(list, 1);
    print_list(list);
    delete_node(list, 3);
    print_list(list);
    free(list);
    return 0;
}