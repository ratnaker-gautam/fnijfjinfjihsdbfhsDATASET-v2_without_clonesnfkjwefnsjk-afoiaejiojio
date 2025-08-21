//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE 100
#define MAX_CHAR 256

typedef struct node {
    char ch;
    int freq;
    struct node *left;
    struct node *right;
} Node;

Node* create_node(char ch, int freq) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->ch = ch;
    new_node->freq = freq;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

void insert_char(Node* root, char ch, int freq) {
    if (root == NULL) {
        root = create_node(ch, freq);
        return;
    }
    if (ch < root->ch) {
        insert_char(root->left, ch, freq);
    } else {
        insert_char(root->right, ch, freq);
    }
}

void build_tree(Node* root, char* str, int len) {
    for (int i = 0; i < len; i++) {
        insert_char(root, str[i], 1);
    }
}

void inorder_traversal(Node* root, char* buffer) {
    if (root == NULL) {
        return;
    }
    inorder_traversal(root->left, buffer);
    strcpy(buffer, (char*)malloc((strlen(buffer) + 1) * sizeof(char)));
    sprintf(buffer, "%c:%d", root->ch, root->freq);
    strcat(buffer, "\n");
    inorder_traversal(root->right, buffer);
}

void free_node(Node* node) {
    if (node == NULL) {
        return;
    }
    free_node(node->left);
    free_node(node->right);
    free(node);
}

int main() {
    char* str = "abracadabra";
    int len = strlen(str);
    Node* root = NULL;
    build_tree(root, str, len);
    char buffer[1024];
    Node* node = root;
    while (node!= NULL) {
        inorder_traversal(node, buffer);
        node = node->right;
    }
    printf("%s\n", buffer);
    free_node(root);
    return 0;
}