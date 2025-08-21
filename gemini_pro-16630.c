//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the node of the binary tree
typedef struct node {
    char *word;
    int count;
    struct node *left;
    struct node *right;
} node;

// Insert a new word into the binary tree
node *insert(node *root, char *word) {
    if (root == NULL) {
        // Create a new node
        node *new_node = (node *)malloc(sizeof(node));
        new_node->word = strdup(word);
        new_node->count = 1;
        new_node->left = NULL;
        new_node->right = NULL;

        // Return the new node
        return new_node;
    } else {
        // Compare the word with the root node
        int cmp = strcmp(word, root->word);

        // If the word is less than the root node, insert it into the left subtree
        if (cmp < 0) {
            root->left = insert(root->left, word);
        }
        // If the word is greater than the root node, insert it into the right subtree
        else if (cmp > 0) {
            root->right = insert(root->right, word);
        }
        // If the word is equal to the root node, increment the count
        else {
            root->count++;
        }

        // Return the root node
        return root;
    }
}

// Count the number of occurrences of a word in a text file
int count_words(node *root, char *filename) {
    // Open the text file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return -1;
    }

    // Read the file line by line
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Split the line into words
        char *words[1024];
        int num_words = 0;
        char *word = strtok(line, " ");
        while (word != NULL) {
            words[num_words++] = word;
            word = strtok(NULL, " ");
        }

        // Insert each word into the binary tree
        for (int i = 0; i < num_words; i++) {
            root = insert(root, words[i]);
        }
    }

    // Close the text file
    fclose(fp);

    // Return the number of words in the text file
    return root->count;
}

// Print the words and their counts in the binary tree
void print_words(node *root) {
    if (root == NULL) {
        return;
    }

    // Print the left subtree
    print_words(root->left);

    // Print the root node
    printf("%s: %d\n", root->word, root->count);

    // Print the right subtree
    print_words(root->right);
}

// Free the memory allocated for the binary tree
void free_tree(node *root) {
    if (root == NULL) {
        return;
    }

    // Free the left subtree
    free_tree(root->left);

    // Free the right subtree
    free_tree(root->right);

    // Free the root node
    free(root->word);
    free(root);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return -1;
    }

    // Create the root node of the binary tree
    node *root = NULL;

    // Count the number of words in the text file
    int num_words = count_words(root, argv[1]);
    if (num_words == -1) {
        return -1;
    }

    // Print the words and their counts in the binary tree
    print_words(root);

    // Free the memory allocated for the binary tree
    free_tree(root);

    return 0;
}