//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_DEPTH 4
#define MAX_NODES (1 << MAX_DEPTH) - 1 

typedef struct Node {
    int value;
    struct Node* left;
    struct Node* right;
    int depth;
} Node;

Node* create_node(int value, int depth) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->value = value;
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->depth = depth;
    return new_node;
}

void* add_children(void* arg) {
    Node* node = (Node*)arg;

    if (node->depth < MAX_DEPTH) {
        node->left = create_node(node->value * 2, node->depth + 1);
        node->right = create_node(node->value * 2 + 1, node->depth + 1);

        pthread_t left_thread, right_thread;
        // Create threads for left and right children
        pthread_create(&left_thread, NULL, add_children, (void*)node->left);
        pthread_create(&right_thread, NULL, add_children, (void*)node->right);

        // Wait for both threads to finish
        pthread_join(left_thread, NULL);
        pthread_join(right_thread, NULL);
    }

    return NULL;
}

void print_tree(Node* root, int space) {
    if (root == NULL) {
        return;
    }
    space += 5;  // Increase distance between levels

    print_tree(root->right, space);

    printf("\n");
    for (int i = 5; i < space; i++) {
        printf(" ");
    }
    printf("%d\n", root->value);

    print_tree(root->left, space);
}

void free_tree(Node* root) {
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main() {
    Node* root = create_node(1, 0);

    pthread_t root_thread;
    pthread_create(&root_thread, NULL, add_children, (void*)root);
    pthread_join(root_thread, NULL);

    printf("Binary Tree Visualization:\n");
    print_tree(root, 0);

    free_tree(root);
    return 0;
}