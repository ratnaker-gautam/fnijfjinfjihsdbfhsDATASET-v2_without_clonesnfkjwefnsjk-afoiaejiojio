//Falcon-180B DATASET v1.0 Category: Binary search trees ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 100

struct node {
    char *word;
    int count;
    struct node *left;
    struct node *right;
};

struct node *create_node(char *word) {
    struct node *new_node = (struct node *) malloc(sizeof(struct node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

void destroy_node(struct node *node) {
    free(node->word);
    free(node);
}

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **) a, *(char **) b);
}

struct node *insert_word(struct node *root, char *word) {
    if (root == NULL) {
        return create_node(word);
    }

    int cmp = strcmp(word, root->word);
    if (cmp < 0) {
        root->left = insert_word(root->left, word);
    } else if (cmp > 0) {
        root->right = insert_word(root->right, word);
    } else {
        root->count++;
    }

    return root;
}

void print_words(struct node *root, void (*visit)(const void *word)) {
    if (root == NULL) {
        return;
    }

    qsort(root->word, strlen(root->word), sizeof(char), compare_words);

    visit(root->word);

    print_words(root->left, visit);
    print_words(root->right, visit);
}

int main() {
    char input[MAX_STRING_LENGTH];
    struct node *root = NULL;

    printf("Enter words, one per line. Type 'done' to finish.\n");
    while (fgets(input, MAX_STRING_LENGTH, stdin)!= NULL) {
        char *word = strtok(input, " \n");
        if (word!= NULL && strcmp(word, "done")!= 0) {
            root = insert_word(root, word);
        }
    }

    printf("Sorted words:\n");
    print_words(root, (void (*)(const void *)) printf);

    destroy_node(root);

    return 0;
}