//Falcon2-11B DATASET v1.0 Category: Classical Circuit Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_SIZE 100
#define MAX_OUTPUT_SIZE 100

typedef struct node {
    int value;
    struct node* next;
} Node;

typedef struct linkedList {
    Node* head;
} LinkedList;

void init_linkedList(LinkedList* l) {
    l->head = NULL;
}

void insert_front(LinkedList* l, int value) {
    Node* new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Error: Out of memory!\n");
        return;
    }
    new_node->value = value;
    new_node->next = l->head;
    l->head = new_node;
}

void insert_back(LinkedList* l, int value) {
    Node* new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Error: Out of memory!\n");
        return;
    }
    new_node->value = value;
    new_node->next = NULL;
    Node* curr = l->head;
    while (curr->next!= NULL) {
        curr = curr->next;
    }
    curr->next = new_node;
}

void delete_front(LinkedList* l) {
    if (l->head == NULL) {
        printf("Error: List is empty!\n");
        return;
    }
    Node* temp = l->head;
    l->head = l->head->next;
    free(temp);
}

void delete_back(LinkedList* l) {
    if (l->head == NULL) {
        printf("Error: List is empty!\n");
        return;
    }
    Node* curr = l->head;
    while (curr->next!= NULL) {
        curr = curr->next;
    }
    Node* temp = curr->next;
    curr->next = NULL;
    free(temp);
}

void print_list(LinkedList* l) {
    Node* curr = l->head;
    while (curr!= NULL) {
        printf("%d ", curr->value);
        curr = curr->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    LinkedList my_list;
    init_linkedList(&my_list);

    insert_front(&my_list, rand() % 100);
    insert_front(&my_list, rand() % 100);
    insert_front(&my_list, rand() % 100);
    insert_front(&my_list, rand() % 100);

    print_list(&my_list);

    delete_front(&my_list);
    delete_front(&my_list);
    delete_front(&my_list);
    delete_front(&my_list);

    print_list(&my_list);

    return 0;
}