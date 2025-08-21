//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char data[50];
    struct node *next;
} Node;

Node *head = NULL;

void add_node(char *data) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Memory error!\n");
        exit(1);
    }
    strcpy(new_node->data, data);
    new_node->next = NULL;
    if (head == NULL) {
        head = new_node;
    } else {
        Node *temp = head;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

void delete_node(char *data) {
    Node *temp = head;
    Node *prev = NULL;
    if (temp!= NULL && strcmp(temp->data, data) == 0) {
        head = temp->next;
        free(temp);
        return;
    }
    while (temp!= NULL && strcmp(temp->data, data)!= 0) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Node not found!\n");
        return;
    }
    prev->next = temp->next;
    free(temp);
}

void print_list() {
    Node *temp = head;
    while (temp!= NULL) {
        printf("%s -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    add_node("Ada Lovelace");
    add_node("Grace Hopper");
    add_node("Alan Turing");
    print_list();
    delete_node("Grace Hopper");
    print_list();
    delete_node("Ada Lovelace");
    print_list();
    delete_node("Alan Turing");
    print_list();
    return 0;
}