//Gemma-7B DATASET v1.0 Category: Data mining ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct Node {
    char data;
    struct Node* next;
} Node;

void insertAtTail(Node** head, char data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

int main() {
    Node* head = NULL;
    insertAtTail(&head, 'a');
    insertAtTail(&head, 'b');
    insertAtTail(&head, 'c');
    insertAtTail(&head, 'd');
    insertAtTail(&head, 'e');

    char query = 'f';
    search(head, query);

    return 0;
}

void search(Node* head, char query) {
    while (head) {
        if (head->data == query) {
            printf("Found!\n");
            return;
        } else if (head->next) {
            head = head->next;
        } else {
            printf("Not found.\n");
            return;
        }
    }
}