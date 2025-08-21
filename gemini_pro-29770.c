//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char letter;
    char *morse;
    struct node *left;
    struct node *right;
} node;

node *new_node(char letter, char *morse) {
    node *n = malloc(sizeof(node));
    n->letter = letter;
    n->morse = morse;
    n->left = NULL;
    n->right = NULL;
    return n;
}

void insert(node **root, char letter, char *morse) {
    if (*root == NULL) {
        *root = new_node(letter, morse);
    } else if (letter < (*root)->letter) {
        insert(&(*root)->left, letter, morse);
    } else {
        insert(&(*root)->right, letter, morse);
    }
}

char *search(node *root, char letter) {
    if (root == NULL) {
        return NULL;
    } else if (root->letter == letter) {
        return root->morse;
    } else if (letter < root->letter) {
        return search(root->left, letter);
    } else {
        return search(root->right, letter);
    }
}

void print_tree(node *root) {
    if (root == NULL) {
        return;
    }

    print_tree(root->left);
    printf("%c: %s\n", root->letter, root->morse);
    print_tree(root->right);
}

void free_tree(node *root) {
    if (root == NULL) {
        return;
    }

    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main() {
    node *root = NULL;

    insert(&root, 'A', ".-");
    insert(&root, 'B', "-...");
    insert(&root, 'C', "-.-.");
    insert(&root, 'D', "-..");
    insert(&root, 'E', ".");
    insert(&root, 'F', "..-.");
    insert(&root, 'G', "--.");
    insert(&root, 'H', "....");
    insert(&root, 'I', "..");
    insert(&root, 'J', ".---");
    insert(&root, 'K', "-.-");
    insert(&root, 'L', ".-..");
    insert(&root, 'M', "--");
    insert(&root, 'N', "-.");
    insert(&root, 'O', "---");
    insert(&root, 'P', ".--.");
    insert(&root, 'Q', "--.-");
    insert(&root, 'R', ".-.");
    insert(&root, 'S', "...");
    insert(&root, 'T', "-");
    insert(&root, 'U', "..-");
    insert(&root, 'V', "...-");
    insert(&root, 'W', ".--");
    insert(&root, 'X', "-..-");
    insert(&root, 'Y', "-.--");
    insert(&root, 'Z', "--..");
    insert(&root, '0', "-----");
    insert(&root, '1', ".----");
    insert(&root, '2', "..---");
    insert(&root, '3', "...--");
    insert(&root, '4', "....-");
    insert(&root, '5', ".....");
    insert(&root, '6', "-....");
    insert(&root, '7', "--...");
    insert(&root, '8', "---..");
    insert(&root, '9', "----.");

    char *text = "Hello World!";

    for (int i = 0; i < strlen(text); i++) {
        char *morse = search(root, text[i]);
        if (morse != NULL) {
            printf("%s ", morse);
        }
    }

    printf("\n");

    free_tree(root);

    return 0;
}