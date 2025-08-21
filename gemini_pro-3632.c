//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_RECURSE_LEN 3

typedef struct node {
    char c;
    int count;
    struct node *left;
    struct node *right;
} node;

node *create_node(char c, int count) {
    node *n = malloc(sizeof(node));
    n->c = c;
    n->count = count;
    n->left = NULL;
    n->right = NULL;
    return n;
}

void insert(node **root, char c) {
    if (*root == NULL) {
        *root = create_node(c, 1);
    } else if ((*root)->c == c) {
        (*root)->count++;
    } else if ((*root)->c < c) {
        insert(&(*root)->right, c);
    } else {
        insert(&(*root)->left, c);
    }
}

void build_tree(node **root, char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        insert(root, str[i]);
    }
}

void print_tree(node *root, char *code) {
    if (root == NULL) {
        return;
    }
    if (root->left == NULL && root->right == NULL) {
        printf("%c: %s\n", root->c, code);
    } else {
        print_tree(root->left, strcat(code, "0"));
        print_tree(root->right, strcat(code, "1"));
    }
}

void compress(char *str, char **compressed) {
    node *root = NULL;
    build_tree(&root, str);
    char code[100];
    print_tree(root, code);
    int len = strlen(str);
    char *c = malloc(len * 8 + 1);
    int i = 0;
    int j = 0;
    while (i < len) {
        node *n = root;
        while (n->left != NULL || n->right != NULL) {
            if (str[i] == n->c) {
                break;
            } else if (str[i] < n->c) {
                n = n->left;
            } else {
                n = n->right;
            }
            c[j++] = (n->left == NULL) ? '0' : '1';
        }
        c[j++] = '1';
        i++;
    }
    c[j] = '\0';
    *compressed = c;
}

void decompress(char *compressed, char **decompressed) {
    node *root = NULL;
    int len = strlen(compressed);
    int i = 0;
    while (i < len) {
        node *n = root;
        while (n->left != NULL || n->right != NULL) {
            if (compressed[i] == '0') {
                n = n->left;
            } else {
                n = n->right;
            }
            i++;
        }
        char *c = malloc(1);
        *c = n->c;
        *decompressed = strcat(*decompressed, c);
        free(c);
    }
}

int main() {
    char str[] = "Hello world";
    char *compressed;
    compress(str, &compressed);
    printf("Compressed: %s\n", compressed);
    char *decompressed;
    decompress(compressed, &decompressed);
    printf("Decompressed: %s\n", decompressed);
    return 0;
}