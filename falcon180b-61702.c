//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_CODES 4096

struct node {
    int freq;
    char ch;
    struct node *left;
    struct node *right;
};

struct node *create_node(int freq, char ch) {
    struct node *newnode = (struct node *)malloc(sizeof(struct node));
    newnode->freq = freq;
    newnode->ch = ch;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

struct node *insert_node(struct node *root, int freq, char ch) {
    struct node *newnode = create_node(freq, ch);
    if (root == NULL) {
        root = newnode;
        return root;
    }
    if (freq < root->freq) {
        root->left = insert_node(root->left, freq, ch);
    } else if (freq > root->freq) {
        root->right = insert_node(root->right, freq, ch);
    }
    return root;
}

struct node *build_tree(char *text, int len) {
    struct node *root = NULL;
    int i;
    for (i = 0; i < len; i++) {
        struct node *newnode = insert_node(root, text[i], text[i]);
    }
    return root;
}

void print_codes(struct node *root, char *code, int len) {
    if (root == NULL)
        return;
    if (root->left == NULL && root->right == NULL) {
        printf("%s %c\n", code, root->ch);
    }
    print_codes(root->left, code, len + 1);
    print_codes(root->right, code, len + 1);
}

void generate_codes(struct node *root, char *code, int len) {
    if (root == NULL)
        return;
    if (root->left == NULL && root->right == NULL) {
        printf("%s %c\n", code, root->ch);
    }
    generate_codes(root->left, code, len + 1);
    generate_codes(root->right, code, len + 1);
}

int main() {
    char text[100] = "Huffman coding example";
    int len = strlen(text);
    struct node *root = build_tree(text, len);
    print_codes(root, "", 0);
    printf("\n");
    generate_codes(root, "", 0);
    return 0;
}