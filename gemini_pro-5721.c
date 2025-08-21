//GEMINI-pro DATASET v1.0 Category: Binary search trees ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <time.h>
#include <stdint.h>

#define NUM_THREADS 4

// Binary search tree node
typedef struct node {
    int data;
    struct node *left;
    struct node *right;
} node;

// Binary search tree
typedef struct tree {
    struct node *root;
} tree;

// Mutex to protect the tree
pthread_mutex_t tree_mutex = PTHREAD_MUTEX_INITIALIZER;

// Thread-specific data
__thread node *local_node;

// Thread function
void *thread_func(void *arg) {

    // Get the tree
    tree *t = (tree *)arg;

    // Allocate a local node
    local_node = malloc(sizeof(node));

    // Insert 1000 random numbers into the tree
    for (int i = 0; i < 1000; i++) {
        // Generate a random number
        int num = rand() % 10000;

        // Insert the number into the tree
        pthread_mutex_lock(&tree_mutex);
        insert(t, num);
        pthread_mutex_unlock(&tree_mutex);
    }

    // Return NULL
    return NULL;
}

// Create a new binary search tree
tree *create_tree() {
    tree *t = malloc(sizeof(tree));
    t->root = NULL;
    return t;
}

// Insert a value into a binary search tree
void insert(tree *t, int value) {
    node *new_node = malloc(sizeof(node));
    new_node->data = value;
    new_node->left = NULL;
    new_node->right = NULL;

    if (t->root == NULL) {
        t->root = new_node;
        return;
    }

    node *current_node = t->root;
    while (true) {
        if (value < current_node->data) {
            if (current_node->left == NULL) {
                current_node->left = new_node;
                return;
            } else {
                current_node = current_node->left;
            }
        } else {
            if (current_node->right == NULL) {
                current_node->right = new_node;
                return;
            } else {
                current_node = current_node->right;
            }
        }
    }
}

// Search for a value in a binary search tree
bool search(tree *t, int value) {
    node *current_node = t->root;

    while (current_node != NULL) {
        if (value == current_node->data) {
            return true;
        } else if (value < current_node->data) {
            current_node = current_node->left;
        } else {
            current_node = current_node->right;
        }
    }

    return false;
}

// Print a binary search tree
void print_tree(tree *t) {
    node *current_node = t->root;

    if (current_node == NULL) {
        printf("Tree is empty\n");
        return;
    }

    printf("Tree:\n");
    while (current_node != NULL) {
        printf("%d ", current_node->data);
        current_node = current_node->left;
    }

    printf("\n");
}

// Free a binary search tree
void free_tree(tree *t) {
    if (t->root == NULL) {
        return;
    }

    node *current_node = t->root;
    while (current_node != NULL) {
        node *next_node = current_node->left;
        free(current_node);
        current_node = next_node;
    }

    free(t);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a new binary search tree
    tree *t = create_tree();

    // Create NUM_THREADS threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, t);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the tree
    print_tree(t);

    // Free the tree
    free_tree(t);

    return 0;
}