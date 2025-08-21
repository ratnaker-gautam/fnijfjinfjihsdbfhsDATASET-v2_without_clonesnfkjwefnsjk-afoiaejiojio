//Falcon-180B DATASET v1.0 Category: Binary search trees ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the node structure for the binary search tree
struct node {
    char *word;
    int count;
    struct node *left;
    struct node *right;
};

// Create a new node with the given word and count
struct node *new_node(char *word, int count) {
    struct node *node = (struct node *)malloc(sizeof(struct node));
    node->word = strdup(word);
    node->count = count;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Compare two words (case-insensitive)
int compare(char *a, char *b) {
    int result = 0;
    while (*a && *b && tolower(*a) == tolower(*b)) {
        a++;
        b++;
    }
    if (*a == 0)
        result = -1;
    else if (*b == 0)
        result = 1;
    return result;
}

// Insert a word into the binary search tree
struct node *insert(struct node *node, char *word) {
    if (node == NULL)
        return new_node(word, 1);
    int result = compare(word, node->word);
    if (result < 0)
        node->left = insert(node->left, word);
    else if (result > 0)
        node->right = insert(node->right, word);
    else
        node->count++;
    return node;
}

// Print the words in the binary search tree in alphabetical order
void print_words(struct node *node) {
    if (node == NULL)
        return;
    print_words(node->left);
    printf("%s (%d)\n", node->word, node->count);
    print_words(node->right);
}

// Main function
int main() {
    // Initialize the binary search tree
    struct node *root = NULL;

    // Read words from standard input and insert them into the tree
    char word[100];
    while (fgets(word, sizeof(word), stdin)!= NULL) {
        char *token = strtok(word, " \n");
        while (token!= NULL) {
            root = insert(root, token);
            token = strtok(NULL, " \n");
        }
    }

    // Print the words in the tree
    printf("Words in alphabetical order:\n");
    print_words(root);

    return 0;
}