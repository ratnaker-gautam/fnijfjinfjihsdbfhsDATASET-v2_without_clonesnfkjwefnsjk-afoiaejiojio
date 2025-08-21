//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char character;
    int frequency;
} Node;

typedef struct {
    Node *left;
    Node *right;
    char character;
    int frequency;
} Tree;

Tree *create_tree(Node *nodes, int size) {
    Tree *tree = malloc(sizeof(Tree));
    tree->left = NULL;
    tree->right = NULL;
    tree->character = '\0';
    tree->frequency = 0;

    for (int i = 0; i < size; i++) {
        if (nodes[i].frequency > 0) {
            if (tree->frequency == 0) {
                tree->character = nodes[i].character;
                tree->frequency = nodes[i].frequency;
            } else if (nodes[i].frequency < tree->frequency) {
                tree->left = create_tree(&nodes[i], 1);
            } else {
                tree->right = create_tree(&nodes[i], 1);
            }
        }
    }

    return tree;
}

void print_tree(Tree *tree) {
    if (tree == NULL) {
        return;
    }

    printf("%c: %d\n", tree->character, tree->frequency);
    print_tree(tree->left);
    print_tree(tree->right);
}

int main() {
    char input[] = "Hello, world!";

    int frequencies[256] = {0};
    for (int i = 0; i < strlen(input); i++) {
        frequencies[input[i]]++;
    }

    Node nodes[256];
    int size = 0;
    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) {
            nodes[size].character = i;
            nodes[size].frequency = frequencies[i];
            size++;
        }
    }

    Tree *tree = create_tree(nodes, size);
    print_tree(tree);

    return 0;
}