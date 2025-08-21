//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_KEY_LEN 20

// Structure to represent a node in the binary search tree
struct node {
    int key;
    char name[MAX_KEY_LEN];
    struct node *left, *right;
};

// Function to create a new node
struct node* new_node(int key, char name[MAX_KEY_LEN]) {
    struct node* node = malloc(sizeof(struct node));
    node->key = key;
    strcpy(node->name, name);
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to insert a node into the binary search tree
void insert_node(struct node** root, int key, char name[MAX_KEY_LEN]) {
    struct node* current = *root;
    struct node* parent = NULL;

    while (current != NULL) {
        if (key < current->key) {
            if (current->left == NULL) {
                current->left = new_node(key, name);
            } else {
                insert_node(&current->left, key, name);
            }
            break;
        } else if (key > current->key) {
            if (current->right == NULL) {
                current->right = new_node(key, name);
            } else {
                insert_node(&current->right, key, name);
            }
            break;
        } else {
            // Key already exists, do nothing
            break;
        }
    }
}

// Function to search for a node in the binary search tree
struct node* search_node(struct node* root, int key) {
    struct node* current = root;

    while (current != NULL) {
        if (key < current->key) {
            current = current->left;
        } else if (key > current->key) {
            current = current->right;
        } else {
            return current;
        }
    }

    return NULL;
}

// Function to print the nodes in the binary search tree
void print_nodes(struct node* root) {
    struct node* current = root;

    while (current != NULL) {
        printf("%d - %s\n", current->key, current->name);
        current = current->left != NULL ? current->left : current->right;
    }
}

int main() {
    srand(time(NULL));

    struct node* root = NULL;

    for (int i = 0; i < 100; i++) {
        int key = rand() % 100;
        char name[MAX_KEY_LEN] = "Random";

        insert_node(&root, key, name);
    }

    print_nodes(root);

    return 0;
}