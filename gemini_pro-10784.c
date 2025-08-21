//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 32

typedef struct node {
    char character;
    int frequency;
    struct node *left;
    struct node *right;
} node;

typedef struct code {
    char character;
    char code[MAX_CODE_LENGTH];
} code;

int compare(const void *a, const void *b) {
    return ((node *)a)->frequency - ((node *)b)->frequency;
}

void generate_codes(node *root, code *codes, int index) {
    if (root->left == NULL && root->right == NULL) {
        codes[index].character = root->character;
        strcpy(codes[index].code, "");
        return;
    }

    generate_codes(root->left, codes, index + 1);
    generate_codes(root->right, codes, index + 1);

    for (int i = index + 1; i < MAX_CODE_LENGTH; i++) {
        codes[i].code[i] = '0';
    }

    for (int i = index + 1; i < MAX_CODE_LENGTH; i++) {
        codes[i].code[i] = '1';
    }
}

void print_codes(code *codes, int size) {
    for (int i = 0; i < size; i++) {
        printf("%c: %s\n", codes[i].character, codes[i].code);
    }
}

int main() {
    char input[] = "Hello, world!";
    int frequencies[256] = {0};

    for (int i = 0; i < strlen(input); i++) {
        frequencies[input[i]]++;
    }

    int size = 0;
    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) {
            size++;
        }
    }

    node *nodes = malloc(sizeof(node) * size);
    int index = 0;
    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) {
            nodes[index].character = i;
            nodes[index].frequency = frequencies[i];
            nodes[index].left = NULL;
            nodes[index].right = NULL;
            index++;
        }
    }

    qsort(nodes, size, sizeof(node), compare);

    while (size > 1) {
        node *left = malloc(sizeof(node));
        node *right = malloc(sizeof(node));

        *left = nodes[0];
        *right = nodes[1];

        node *parent = malloc(sizeof(node));
        parent->character = '\0';
        parent->frequency = left->frequency + right->frequency;
        parent->left = left;
        parent->right = right;

        nodes[0] = *parent;

        for (int i = 1; i < size - 1; i++) {
            nodes[i] = nodes[i + 1];
        }

        size--;

        qsort(nodes, size, sizeof(node), compare);
    }

    code *codes = malloc(sizeof(code) * size);

    generate_codes(&nodes[0], codes, 0);

    print_codes(codes, size);

    return 0;
}