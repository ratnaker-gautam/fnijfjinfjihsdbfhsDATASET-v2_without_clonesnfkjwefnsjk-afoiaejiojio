//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the structure of a node in the syntax tree
typedef struct node {
    char *word;
    struct node *left;
    struct node *right;
} Node;

// Function prototypes
Node *newNode(char *word);
Node *parse(char *sentence);
void printTree(Node *root, int space);

// Recursive function to parse a sentence and build a syntax tree
Node *parse(char *sentence) {
    Node *root = NULL;
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        if (isalpha(word[0])) {
            root = newNode(word);
            root->left = parse(word + 1);
        } else {
            root = newNode(word);
            root->right = parse(word + 1);
        }
        word = strtok(NULL, " ");
    }
    return root;
}

// Function to create a new node in the syntax tree
Node *newNode(char *word) {
    Node *node = (Node *) malloc(sizeof(Node));
    node->word = word;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Recursive function to print the syntax tree
void printTree(Node *root, int space) {
    if (root == NULL)
        return;
    space += 10;
    printTree(root->right, space);
    printf("\n");
    for (int i = 10; i < space; i++)
        printf(" ");
    printf("%s\n", root->word);
    printTree(root->left, space);
}

// Main function to read a sentence from the user and build a syntax tree
int main() {
    char sentence[1024];
    printf("Enter a sentence:\n");
    fgets(sentence, sizeof(sentence), stdin);
    Node *root = parse(sentence);
    printf("Syntax tree:\n");
    printTree(root, 0);
    return 0;
}