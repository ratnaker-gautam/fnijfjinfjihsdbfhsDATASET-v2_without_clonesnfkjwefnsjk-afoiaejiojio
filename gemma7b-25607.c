//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char data;
    struct Node* next;
} Node;

void compress(Node* head) {
    Node* current = head;
    Node* previous = NULL;
    char previousCharacter = '\0';
    int count = 1;

    while (current) {
        if (previousCharacter == current->data) {
            count++;
        } else {
            if (previousCharacter != '\0') {
                fprintf(stdout, "%c%d ", previousCharacter, count);
            }
            previousCharacter = current->data;
            count = 1;
        }

        current = current->next;
    }

    if (previousCharacter != '\0') {
        fprintf(stdout, "%c%d ", previousCharacter, count);
    }
}

int main() {
    Node* head = NULL;
    head = newNode(head, 'a');
    head = newNode(head, 'a');
    head = newNode(head, 'b');
    head = newNode(head, 'b');
    head = newNode(head, 'c');

    compress(head);

    return 0;
}

void newNode(Node* head, char data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
        head = newNode;
    }

    return head;
}