//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SIZE 256

// Node structure for linked list
typedef struct Node {
    char data;
    int count;
    struct Node* next;
} Node;

// Function to create a new node
Node* createNode(char data, int count) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->count = count;
    newNode->next = NULL;
    return newNode;
}

// Function to compress the string using a simple run-length encoding
char* compress(const char* input) {
    if (!input || strlen(input) == 0)
        return NULL;

    Node* head = NULL;
    Node* current = NULL;

    int length = strlen(input);
    
    for (int i = 0; i < length; ) {
        char currentCharacter = input[i];
        int count = 0;
        
        while (i < length && input[i] == currentCharacter) {
            count++;
            i++;
        }

        Node* newNode = createNode(currentCharacter, count);
        if (!head) {
            head = newNode;
            current = head;
        } else {
            current->next = newNode;
            current = newNode;
        }
    }

    // Create the compressed output string
    char* output = (char*)malloc(MAX_SIZE);
    char* ptr = output;
    current = head;

    while (current) {
        ptr += sprintf(ptr, "%c%d", current->data, current->count);
        Node* temp = current;
        current = current->next;
        free(temp);
    }

    *ptr = '\0'; // Null-terminate the string
    return output;
}

// Function to decompress the string back to the original
char* decompress(const char* input) {
    if (!input || strlen(input) == 0)
        return NULL;

    char* output = (char*)malloc(MAX_SIZE);
    char* ptr = output;
    int length = strlen(input);

    for (int i = 0; i < length; ) {
        char currentCharacter = input[i++];
        int count = 0;

        while (i < length && input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }

        for (int j = 0; j < count; j++) {
            *ptr++ = currentCharacter;
        }
    }

    *ptr = '\0'; // Null-terminate the string
    return output;
}

int main() {
    const char* inputString = "aaabbbccccda";
    printf("Original String: %s\n", inputString);

    char* compressedString = compress(inputString);
    printf("Compressed String: %s\n", compressedString);

    char* decompressedString = decompress(compressedString);
    printf("Decompressed String: %s\n", decompressedString);

    // Free memory
    free(compressedString);
    free(decompressedString);
    
    return 0;
}