//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char data;
    struct Node* next;
} Node;

typedef struct Compressor {
    Node* head;
    int size;
    char** buffer;
    int bufferSize;
    int currentPosition;
    int compressionRatio;
} Compressor;

void initializeCompressor(Compressor* compressor) {
    compressor->head = NULL;
    compressor->size = 0;
    compressor->buffer = NULL;
    compressor->bufferSize = MAX_BUFFER_SIZE;
    compressor->currentPosition = 0;
    compressor->compressionRatio = 0;
}

void insertNode(Compressor* compressor, char data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (compressor->head == NULL) {
        compressor->head = newNode;
    } else {
        compressor->head->next = newNode;
    }

    compressor->size++;
}

void compress(Compressor* compressor) {
    int i = 0;
    char previousChar = '\0';
    int count = 1;

    for (i = 0; i < compressor->size; i++) {
        char currentChar = compressor->head->data;

        if (previousChar == currentChar) {
            count++;
        } else {
            insertNode(compressor, previousChar);
            insertNode(compressor, count);
            previousChar = currentChar;
            count = 1;
        }
    }

    insertNode(compressor, previousChar);
    insertNode(compressor, count);
}

int main() {
    Compressor* compressor = malloc(sizeof(Compressor));
    initializeCompressor(compressor);

    insertNode(compressor, 'a');
    insertNode(compressor, 'a');
    insertNode(compressor, 'b');
    insertNode(compressor, 'b');
    insertNode(compressor, 'c');

    compress(compressor);

    printf("Compressed data:");
    for (Node* node = compressor->head; node; node = node->next) {
        printf("%c ", node->data);
    }

    printf("\n");

    printf("Compression ratio: %d%%", compressor->compressionRatio);

    return 0;
}