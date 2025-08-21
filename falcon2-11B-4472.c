//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: decentralized
// file: huffman.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char symbol;
    int freq;
    struct node *left;
    struct node *right;
} Node;

Node* createNode(char symbol, int freq) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->symbol = symbol;
    node->freq = freq;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void insert(Node** root, char symbol, int freq) {
    if (*root == NULL) {
        *root = createNode(symbol, freq);
    } else {
        Node* current = *root;
        while (current!= NULL) {
            if (symbol < current->symbol) {
                if (current->left == NULL) {
                    current->left = createNode(symbol, freq);
                    break;
                }
                current = current->left;
            } else {
                if (current->right == NULL) {
                    current->right = createNode(symbol, freq);
                    break;
                }
                current = current->right;
            }
        }
    }
}

void printTree(Node* root) {
    if (root == NULL) {
        return;
    }
    printTree(root->left);
    printf("%c %d\n", root->symbol, root->freq);
    printTree(root->right);
}

void huffmanEncoding(Node* root, char* input, int len) {
    if (root == NULL) {
        return;
    }
    if (len > 0) {
        Node* current = root;
        while (len > 0) {
            if (current->symbol == '0') {
                huffmanEncoding(current->left, input, len - 1);
            } else if (current->symbol == '1') {
                huffmanEncoding(current->right, input, len - 1);
            } else {
                int i = 0;
                while (input[i]!= '\0') {
                    i++;
                }
                int j = 0;
                while (j < len - 1) {
                    if (input[j] == '0') {
                        input[j] = '1';
                        j++;
                    } else if (input[j] == '1') {
                        input[j] = '0';
                        j++;
                    } else {
                        j++;
                    }
                }
                j--;
                input[j] = '\0';
                printf("%s\n", input);
                break;
            }
            current = current->left;
        }
    }
}

int main() {
    Node* root = NULL;
    char* input = "abracadabra";
    int len = strlen(input);
    insert(&root, 'a', 3);
    insert(&root, 'b', 1);
    insert(&root, 'r', 2);
    insert(&root, 'c', 1);
    insert(&root, 'd', 1);
    insert(&root, 'a', 3);
    insert(&root, 'r', 2);
    insert(&root, 'a', 3);
    insert(&root, 'b', 1);
    insert(&root, 'r', 2);
    insert(&root, 'a', 3);
    insert(&root, 'c', 1);
    insert(&root, 'd', 1);
    printTree(root);
    huffmanEncoding(root, input, len);
    return 0;
}