//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_CHAR 256
#define MIN_FREQUENCY 5
#define BLOCK_SIZE 4096
#define HUFF_TREE_SIZE 512
#define HUFF_TREE_THRESHOLD 5

typedef struct Node {
    char symbol;
    unsigned char frequency;
    struct Node *left;
    struct Node *right;
} Node;

Node *createNode(char symbol, unsigned char frequency) {
    Node *newNode = (Node *) malloc(sizeof(Node));
    newNode->symbol = symbol;
    newNode->frequency = frequency;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void huffmanEncode(char *input, unsigned char *output, int length) {
    Node *left = NULL, *right = NULL, *parent = NULL;
    Node **nodes = (Node **) calloc(length + 1, sizeof(Node *));

    for (int i = 0; i < length; i++) {
        nodes[i] = createNode(input[i], 1);
        if (i == 0) {
            left = nodes[i];
            right = NULL;
            continue;
        }

        if (nodes[i-1]->frequency < nodes[i]->frequency) {
            left = nodes[i-1];
            right = nodes[i];
        } else {
            left = nodes[i];
            right = nodes[i-1];
        }

        parent = createNode('\0', nodes[i-1]->frequency + nodes[i]->frequency);
        parent->left = left;
        parent->right = right;

        nodes[i] = parent;
    }

    Node *current = nodes[length - 1];
    for (int i = HUFF_TREE_SIZE - 1; i >= 0; i--) {
        output[current->frequency] |= current->symbol << (8 * (8 - (i + 1)));
        if (current->left != NULL)
            current = current->left;
        else
            current = current->right;
    }

    free(nodes);
}

void compressBlock(FILE *input, FILE *output) {
    char inputBuffer[BLOCK_SIZE];
    unsigned char outputBuffer[HUFF_TREE_SIZE];
    char inputString[BLOCK_SIZE];
    int length = 0;

    while (fread(inputBuffer, sizeof(char), BLOCK_SIZE, input)) {
        strncpy(inputString, inputBuffer, BLOCK_SIZE);
        inputString[BLOCK_SIZE] = '\0';
        length = strlen(inputString);

        huffmanEncode(inputString, outputBuffer, length);

        fwrite(outputBuffer, sizeof(unsigned char), HUFF_TREE_SIZE, output);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input.bin> <output.bin>\n", argv[0]);
        return 1;
    }

    FILE *inputFile = fopen(argv[1], "rb");
    if (inputFile == NULL) {
        perror("Error opening input file.\n");
        return 1;
    }

    FILE *outputFile = fopen(argv[2], "wb");
    if (outputFile == NULL) {
        perror("Error opening output file.\n");
        fclose(inputFile);
        return 1;
    }

    srand(time(NULL));

    compressBlock(inputFile, outputFile);

    fclose(inputFile);
    fclose(outputFile);

    printf("Compression completed successfully!\n");

    return 0;
}