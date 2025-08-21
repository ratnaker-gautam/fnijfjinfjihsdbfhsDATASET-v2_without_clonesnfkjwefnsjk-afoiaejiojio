//Falcon-180B DATASET v1.0 Category: Memory management ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct node {
    char *data;
    struct node *next;
} Node;

Node *head = NULL;

void push(char *data) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Memory Error: Not enough memory to allocate\n");
        exit(1);
    }
    new_node->data = (char *)malloc(strlen(data) + 1);
    if (new_node->data == NULL) {
        printf("Memory Error: Not enough memory to allocate\n");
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

void pop() {
    if (head == NULL) {
        printf("Error: Stack is empty\n");
        exit(1);
    }
    Node *temp = head;
    head = head->next;
    free(temp->data);
    free(temp);
}

void display() {
    Node *temp = head;
    while (temp!= NULL) {
        printf("%s ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    push("Hello");
    push("World");
    display();
    pop();
    display();
    push("Hello");
    push("World");
    push("Again");
    display();
    pop();
    display();
    pop();
    pop();
    return 0;
}