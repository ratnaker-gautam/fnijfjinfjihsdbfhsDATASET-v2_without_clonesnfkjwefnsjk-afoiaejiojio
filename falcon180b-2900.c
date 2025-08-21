//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_SYMBOLS 256
#define INIT_FREQ 1

struct node {
    char ch;
    int freq;
    struct node* left;
    struct node* right;
};

struct node* createnode(char ch, int freq) {
    struct node* newnode = (struct node*) malloc(sizeof(struct node));
    newnode->ch = ch;
    newnode->freq = freq;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

struct node* insert(struct node* root, char ch, int freq) {
    if (root == NULL) {
        root = createnode(ch, freq);
        return root;
    }
    if (ch < root->ch) {
        root->left = insert(root->left, ch, freq);
    } else {
        root->right = insert(root->right, ch, freq);
    }
    return root;
}

struct node* buildtree(char text[], int n) {
    struct node* root = NULL;
    int i;
    for (i = 0; i < n; i++) {
        root = insert(root, text[i], INIT_FREQ);
    }
    return root;
}

void encode(struct node* root, char text[], int n, FILE* fp) {
    int i;
    if (root == NULL) {
        fprintf(fp, "NULL\n");
        return;
    }
    encode(root->left, text, n, fp);
    encode(root->right, text, n, fp);
    fprintf(fp, "%c %d\n", root->ch, root->freq);
}

void decode(struct node* root, char text[], int n, FILE* fp) {
    int i;
    if (root == NULL) {
        fprintf(fp, "NULL\n");
        return;
    }
    fprintf(fp, "%c %d\n", root->ch, root->freq);
    decode(root->left, text, n, fp);
    decode(root->right, text, n, fp);
}

int main() {
    char text[] = "This is a test of Huffman coding algorithm. ";
    int n = strlen(text);
    struct node* root = buildtree(text, n);
    encode(root, text, n, stdout);
    fprintf(stdout, "\n");
    decode(root, text, n, stdout);
    return 0;
}