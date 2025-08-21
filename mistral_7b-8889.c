//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct Node {
    char data;
    struct Node* next;
} Node;

Node* createNode(char data) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertAtEnd(Node** head, char data) {
    Node* newNode = createNode(data);
    Node* temp = *head;

    if (*head == NULL) {
        *head = newNode;
        return;
    }

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
}

bool isMagic(char* str) {
    int len = strlen(str);

    Node* head = NULL;
    Node* two = NULL;
    Node* one = NULL;

    for (int i = 0; i < len; i++) {
        one = head;
        head = createNode(str[i]);
        if (head == NULL)
            return false;

        if (two != NULL)
            one->next = two;

        two = head;
    }

    Node* temp = head;
    while (temp != NULL && temp->next != NULL) {
        if (temp->data != (temp->next)->data) {
            freeStringList(head);
            return false;
        }
        temp = temp->next;
    }

    freeStringList(head);
    return true;
}

void freeStringList(Node* head) {
    Node* current = head;
    while (current != NULL) {
        Node* temp = current->next;
        free(current);
        current = temp;
    }
}

int main() {
    char input[100];

    printf("Welcome to The Enchanted String Forest!\n");
    printf("Enter a magical string (same letters): ");
    scanf("%s", input);

    if (isMagic(input))
        printf("Your string is magical!\n");
    else
        printf("Your string is not magical.\n");

    return 0;
}

// The string manipulation happens in the isMagic function
// It checks if a given string is magical by creating a singly linked list of its characters
// Two consecutive nodes will always have the same data
// If at any point the data of two consecutive nodes is different, the string is not magical
// The linked list is freed after checking