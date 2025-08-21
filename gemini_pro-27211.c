//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// A node in a binary tree
struct node {
    int data;
    struct node *left;
    struct node *right;
};

// A binary tree
struct tree {
    struct node *root;
};

// Create a new node
struct node *create_node(int data) {
    struct node *new_node = malloc(sizeof(struct node));
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// Insert a new node into a binary tree
void insert_node(struct tree *tree, struct node *new_node) {
    if (tree->root == NULL) {
        tree->root = new_node;
    } else {
        struct node *current_node = tree->root;
        while (true) {
            if (new_node->data < current_node->data) {
                if (current_node->left == NULL) {
                    current_node->left = new_node;
                    break;
                } else {
                    current_node = current_node->left;
                }
            } else {
                if (current_node->right == NULL) {
                    current_node->right = new_node;
                    break;
                } else {
                    current_node = current_node->right;
                }
            }
        }
    }
}

// Search for a node in a binary tree
struct node *search_node(struct tree *tree, int data) {
    struct node *current_node = tree->root;
    while (current_node != NULL) {
        if (current_node->data == data) {
            return current_node;
        } else if (data < current_node->data) {
            current_node = current_node->left;
        } else {
            current_node = current_node->right;
        }
    }
    return NULL;
}

// Print a binary tree in a preorder traversal
void preorder_traversal(struct node *root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder_traversal(root->left);
        preorder_traversal(root->right);
    }
}

// Print a binary tree in an inorder traversal
void inorder_traversal(struct node *root) {
    if (root != NULL) {
        inorder_traversal(root->left);
        printf("%d ", root->data);
        inorder_traversal(root->right);
    }
}

// Print a binary tree in a postorder traversal
void postorder_traversal(struct node *root) {
    if (root != NULL) {
        postorder_traversal(root->left);
        postorder_traversal(root->right);
        printf("%d ", root->data);
    }
}

// Print a binary tree in a level-order traversal
void level_order_traversal(struct node *root) {
    if (root == NULL) {
        return;
    }

    // Create a queue to store the nodes that need to be visited
    struct node **queue = malloc(sizeof(struct node *) * 100);
    int front = 0;
    int rear = 0;

    // Enqueue the root node
    queue[rear++] = root;

    // While there are nodes in the queue, visit them and enqueue their children
    while (front != rear) {
        // Dequeue the next node from the queue
        struct node *current_node = queue[front++];

        // Visit the node
        printf("%d ", current_node->data);

        // Enqueue the node's children
        if (current_node->left != NULL) {
            queue[rear++] = current_node->left;
        }
        if (current_node->right != NULL) {
            queue[rear++] = current_node->right;
        }
    }

    // Free the queue
    free(queue);
}

int main() {
    // Create a new binary tree
    struct tree *tree = malloc(sizeof(struct tree));
    tree->root = NULL;

    // Insert some nodes into the binary tree
    insert_node(tree, create_node(10));
    insert_node(tree, create_node(5));
    insert_node(tree, create_node(15));
    insert_node(tree, create_node(2));
    insert_node(tree, create_node(7));
    insert_node(tree, create_node(12));
    insert_node(tree, create_node(20));

    // Print the binary tree in a preorder traversal
    printf("Preorder traversal: ");
    preorder_traversal(tree->root);
    printf("\n");

    // Print the binary tree in an inorder traversal
    printf("Inorder traversal: ");
    inorder_traversal(tree->root);
    printf("\n");

    // Print the binary tree in a postorder traversal
    printf("Postorder traversal: ");
    postorder_traversal(tree->root);
    printf("\n");

    // Print the binary tree in a level-order traversal
    printf("Level-order traversal: ");
    level_order_traversal(tree->root);
    printf("\n");

    // Search for a node in the binary tree
    struct node *found_node = search_node(tree, 12);
    if (found_node != NULL) {
        printf("Found node with data %d\n", found_node->data);
    } else {
        printf("Node not found\n");
    }

    // Free the binary tree
    free(tree);

    return 0;
}