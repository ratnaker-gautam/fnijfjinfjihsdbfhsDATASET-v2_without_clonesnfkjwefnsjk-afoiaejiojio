//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char data;
    struct Node* next;
} Node;

int main() {
    char text[] = "Romeo and Juliet";
    int textLength = strlen(text);
    Node* head = NULL;

    // Convert text into a linked list
    for (int i = 0; i < textLength; i++) {
        Node* newNode = malloc(sizeof(Node));
        newNode->data = text[i];
        newNode->next = head;
        head = newNode;
    }

    // Compress the list
    Node* current = head;
    Node* previous = NULL;
    int compressedLength = 0;
    char previousCharacter = '\0';
    while (current) {
        if (previousCharacter == current->data) {
            compressedLength++;
        } else {
            previousCharacter = current->data;
            compressedLength = 1;
        }

        previous = current;
        current = current->next;
    }

    // Print the compressed text
    printf("Compressed text: ");
    previous = head;
    while (previous) {
        for (int i = 0; i < compressedLength; i++) {
            printf("%c ", previous->data);
        }

        previous = previous->next;
    }

    return 0;
}