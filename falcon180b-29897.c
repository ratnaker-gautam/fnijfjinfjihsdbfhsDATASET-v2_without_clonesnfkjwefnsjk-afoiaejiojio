//Falcon-180B DATASET v1.0 Category: Binary search trees ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a node in the binary search tree.
typedef struct node {
    char word[50];
    int count;
    struct node* left;
    struct node* right;
} Node;

// Function to create a new node with the given word and count.
Node* createNode(char* word, int count) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }
    strcpy(newNode->word, word);
    newNode->count = count;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Function to insert a word into the binary search tree.
void insertWord(Node* root, char* word) {
    if (root == NULL) {
        root = createNode(word, 1);
        return;
    }

    if (strcmp(root->word, word) == 0) {
        root->count++;
        return;
    }

    if (strcmp(word, root->word) < 0) {
        insertWord(root->left, word);
    } else {
        insertWord(root->right, word);
    }
}

// Function to print the words in the binary search tree in alphabetical order.
void printWords(Node* root) {
    if (root == NULL) {
        return;
    }

    printWords(root->left);

    printf("%s: %d\n", root->word, root->count);

    printWords(root->right);
}

// Function to search for a word in the binary search tree.
Node* searchWord(Node* root, char* word) {
    if (root == NULL || strcmp(root->word, word) == 0) {
        return root;
    }

    if (strcmp(word, root->word) < 0) {
        return searchWord(root->left, word);
    } else {
        return searchWord(root->right, word);
    }
}

int main() {
    Node* root = NULL;

    // Insert some words into the binary search tree.
    insertWord(root, "apple");
    insertWord(root, "banana");
    insertWord(root, "cherry");
    insertWord(root, "date");
    insertWord(root, "elderberry");
    insertWord(root, "fig");

    // Print the words in the binary search tree in alphabetical order.
    printf("Words in alphabetical order:\n");
    printWords(root);

    // Search for a word in the binary search tree.
    Node* foundNode = searchWord(root, "cherry");
    if (foundNode!= NULL) {
        printf("Found '%s' with count %d.\n", foundNode->word, foundNode->count);
    } else {
        printf("Could not find 'cherry'.\n");
    }

    return 0;
}