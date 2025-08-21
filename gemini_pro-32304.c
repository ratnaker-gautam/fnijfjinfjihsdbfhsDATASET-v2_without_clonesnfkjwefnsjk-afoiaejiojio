//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A node in the suffix tree
typedef struct node {
    struct node *children[26];
    int index;
    int length;
} node;

// Create a new node
node *new_node(int index, int length) {
    node *n = malloc(sizeof(node));
    for (int i = 0; i < 26; i++) {
        n->children[i] = NULL;
    }
    n->index = index;
    n->length = length;
    return n;
}

// Insert a string into the suffix tree
void insert(node *root, char *str) {
    int len = strlen(str);
    node *curr = root;
    for (int i = 0; i < len; i++) {
        int index = str[i] - 'a';
        if (curr->children[index] == NULL) {
            curr->children[index] = new_node(i, 1);
        }
        curr = curr->children[index];
        curr->length++;
    }
}

// Find the longest repeated substring in the given string
char *longest_repeated_substring(char *str) {
    int len = strlen(str);
    node *root = new_node(-1, 0);
    for (int i = 0; i < len; i++) {
        insert(root, str + i);
    }

    int max_length = 0;
    int max_index = -1;
    find_max_length(root, &max_length, &max_index);

    char *result = malloc(max_length + 1);
    for (int i = max_index; i < max_index + max_length; i++) {
        result[i - max_index] = str[i];
    }
    result[max_length] = '\0';
    return result;
}

// Find the longest repeated substring in the suffix tree
void find_max_length(node *root, int *max_length, int *max_index) {
    for (int i = 0; i < 26; i++) {
        if (root->children[i] != NULL) {
            find_max_length(root->children[i], max_length, max_index);
            if (root->children[i]->length > *max_length) {
                *max_length = root->children[i]->length;
                *max_index = root->children[i]->index;
            }
        }
    }
}

// Print the suffix tree
void print_tree(node *root, char *str) {
    for (int i = 0; i < 26; i++) {
        if (root->children[i] != NULL) {
            printf("%s%c (%d, %d)\n", str, i + 'a', root->children[i]->index, root->children[i]->length);
            print_tree(root->children[i], str + 1);
        }
    }
}

// Free the suffix tree
void free_tree(node *root) {
    for (int i = 0; i < 26; i++) {
        if (root->children[i] != NULL) {
            free_tree(root->children[i]);
        }
    }
    free(root);
}

int main() {
    char *str = "banana";
    char *result = longest_repeated_substring(str);
    printf("The longest repeated substring in %s is %s\n", str, result);
    free(result);
    return 0;
}