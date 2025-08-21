//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a node in the database
struct node {
    int key;
    struct node *left, *right;
};

// Function to create a new node
struct node* new_node(int key) {
    struct node* node = (struct node*) malloc(sizeof(struct node));
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to insert a key into the database
void insert(struct node** root, int key) {
    if (*root == NULL) {
        *root = new_node(key);
    } else if (key < (*root)->key) {
        insert(&(*root)->left, key);
    } else {
        insert(&(*root)->right, key);
    }
}

// Function to search for a key in the database
struct node* search(struct node** root, int key) {
    if (*root == NULL) {
        return NULL;
    } else if ((*root)->key == key) {
        return *root;
    } else if (key < (*root)->key) {
        return search(&(*root)->left, key);
    } else {
        return search(&(*root)->right, key);
    }
}

// Function to retrieve a value from the database
int retrieve(struct node** root, int key) {
    struct node* node = search(root, key);
    if (node != NULL) {
        return node->key;
    } else {
        return -1;
    }
}

// Function to delete a key from the database
void delete(struct node** root, int key) {
    if (*root == NULL) {
        return;
    } else if ((*root)->key == key) {
        if ((*root)->left == NULL && (*root)->right == NULL) {
            free(*root);
            *root = NULL;
        } else if ((*root)->left != NULL) {
            *root = (*root)->left;
        } else {
            *root = (*root)->right;
        }
    } else if (key < (*root)->key) {
        delete(&(*root)->left, key);
    } else {
        delete(&(*root)->right, key);
    }
}

int main() {
    struct node* root = NULL;

    insert(&root, 5);
    insert(&root, 2);
    insert(&root, 8);
    insert(&root, 3);
    insert(&root, 6);
    insert(&root, 1);

    printf("Preorder traversal: ");
    traverse(root);
    printf("\nInorder traversal: ");
    traverse(root, NULL, NULL);
    printf("\nPostorder traversal: ");
    traverse(root, NULL, NULL);

    delete(&root, 5);

    printf("Preorder traversal: ");
    traverse(root);
    printf("\nInorder traversal: ");
    traverse(root, NULL, NULL);
    printf("\nPostorder traversal: ");
    traverse(root, NULL, NULL);

    return 0;
}

// Function to traverse the database in preorder, inorder, or postorder style
void traverse(struct node** root, struct node** current, int order) {
    if (*root != NULL) {
        if (order == 1) {
            printf("%d ", (*root)->key);
        } else if (order == 2) {
            traverse((*root)->left, current, order - 1);
            printf("%d ", (*root)->key);
            traverse((*root)->right, current, order - 1);
        } else {
            traverse((*root)->left, current, order - 1);
            traverse((*root)->right, current, order - 1);
        }
        if (current != NULL) {
            *current = (*root)->left;
        }
    }
    *root = (*root)->right;
}