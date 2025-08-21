//Code Llama-13B DATASET v1.0 Category: Data structures visualization ; Style: surrealist
// Surrealist Data Structures Visualization
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structures
struct node {
    char key;
    struct node *left;
    struct node *right;
};

struct tree {
    struct node *root;
};

struct list {
    struct node *head;
    struct node *tail;
};

// Functions
void insert_node(struct node **head, char key) {
    struct node *new_node = malloc(sizeof(struct node));
    new_node->key = key;
    new_node->left = NULL;
    new_node->right = NULL;

    if (*head == NULL) {
        *head = new_node;
    } else {
        struct node *temp = *head;
        while (temp->left != NULL) {
            temp = temp->left;
        }
        temp->left = new_node;
    }
}

void insert_list(struct list *list, char key) {
    struct node *new_node = malloc(sizeof(struct node));
    new_node->key = key;
    new_node->left = NULL;
    new_node->right = NULL;

    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->right = new_node;
        list->tail = new_node;
    }
}

void print_list(struct list *list) {
    struct node *temp = list->head;
    while (temp != NULL) {
        printf("%c ", temp->key);
        temp = temp->right;
    }
    printf("\n");
}

void print_tree(struct tree *tree) {
    struct node *temp = tree->root;
    while (temp != NULL) {
        printf("%c ", temp->key);
        temp = temp->left;
    }
    printf("\n");
}

int main() {
    struct tree *tree = malloc(sizeof(struct tree));
    tree->root = NULL;

    struct list *list = malloc(sizeof(struct list));
    list->head = NULL;
    list->tail = NULL;

    // Insert nodes
    insert_node(&tree->root, 'A');
    insert_node(&tree->root, 'B');
    insert_node(&tree->root, 'C');
    insert_node(&tree->root, 'D');
    insert_node(&tree->root, 'E');
    insert_node(&tree->root, 'F');
    insert_node(&tree->root, 'G');

    // Insert list
    insert_list(list, 'H');
    insert_list(list, 'I');
    insert_list(list, 'J');
    insert_list(list, 'K');
    insert_list(list, 'L');

    // Print list
    print_list(list);

    // Print tree
    print_tree(tree);

    return 0;
}