//MISTRAL-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char ch;
    int freq;
    struct Node *left, *right;
} Node;

void buildTree(char *str, int len, Node **root) {
    int i;
    Node *left, *right, *newNode;

    if (*root = (Node *)malloc(sizeof(Node))) {
        (*root)->ch = str[0];
        (*root)->freq = 1;
        (*root)->left = (*root)->right = NULL;

        for (i = 1; i < len; i++) {
            if (!(*root = (Node *)malloc(sizeof(Node)))) {
                free(newNode);
                return;
            }

            newNode = *root;

            if (!(newNode->left = (Node *)malloc(sizeof(Node)))) {
                free(newNode);
                free(*root);
                return;
            }

            newNode->left->ch = str[i];
            newNode->left->freq = 1;

            if (i < len - 1) {
                if (!(newNode->right = (Node *)malloc(sizeof(Node)))) {
                    free(newNode->left);
                    free(newNode);
                    free(*root);
                    return;
                }

                newNode->right->ch = str[i + 1];
                newNode->right->freq = 1;

                i += 1;

                buildTree(str + i, len - i, &newNode->right);
            }

            if (newNode->freq > (newNode->left ? newNode->left->freq : 0)) {
                Node *temp = newNode->left;
                newNode->left = newNode->right;
                newNode->right = temp;
            }
        }
    }

    *root = (*root)->left;
}

void printCodes(Node *root, char code[26]) {
    if (!root)
        return;

    if (root->ch != '\0') {
        printCodes(root->left, code);
        printf("%c : %s\n", root->ch, code);
        printCodes(root->right, code);
    }
}

int main() {
    char str[] = "this is a huffman coding example program";
    Node *root;
    char codes[26];

    buildTree(str, strlen(str), &root);
    printCodes(root, codes);

    free(root);

    return 0;
}