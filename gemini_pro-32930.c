//GEMINI-pro DATASET v1.0 Category: Binary search trees ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 4

typedef struct node {
    int data;
    struct node *left;
    struct node *right;
} node_t;

node_t *root = NULL;

pthread_mutex_t lock;

void insert(int data) {
    pthread_mutex_lock(&lock);

    node_t *new_node = malloc(sizeof(node_t));
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;

    if (root == NULL) {
        root = new_node;
    } else {
        node_t *current = root;
        while (1) {
            if (data < current->data) {
                if (current->left == NULL) {
                    current->left = new_node;
                    break;
                } else {
                    current = current->left;
                }
            } else {
                if (current->right == NULL) {
                    current->right = new_node;
                    break;
                } else {
                    current = current->right;
                }
            }
        }
    }

    pthread_mutex_unlock(&lock);
}

void *search(void *arg) {
    int data = *(int *)arg;

    pthread_mutex_lock(&lock);

    node_t *current = root;
    while (current != NULL) {
        if (data == current->data) {
            printf("Found %d in the tree.\n", data);
            break;
        } else if (data < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    if (current == NULL) {
        printf("Could not find %d in the tree.\n", data);
    }

    pthread_mutex_unlock(&lock);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int data[NUM_THREADS] = {10, 20, 30, 40};

    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, search, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);

    return 0;
}