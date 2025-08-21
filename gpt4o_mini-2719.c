//GPT-4o-mini DATASET v1.0 Category: Binary search trees ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 4
#define MAX_ELEMENTS 100

// Define a struct for a tree node
typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
} Node;

// Define a struct for passing multiple arguments to threads
typedef struct ThreadData {
    Node* root;
    int* elements;
    int start;
    int end;
} ThreadData;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Function to insert data into the binary search tree
Node* insert(Node* node, int data) {
    if (node == NULL) {
        return createNode(data);
    }
    if (data < node->data) {
        node->left = insert(node->left, data);
    } else {
        node->right = insert(node->right, data);
    }
    return node;
}

// Function to print the tree in order
void inOrder(Node* node) {
    if (node == NULL) {
        return;
    }
    inOrder(node->left);
    printf("%d ", node->data);
    inOrder(node->right);
}

// Thread function to insert elements into the BST
void* insertElements(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    for (int i = data->start; i < data->end; i++) {
        data->root = insert(data->root, data->elements[i]);
    }
    return NULL;
}

int main() {
    // Create an array of integers
    int elements[MAX_ELEMENTS];
    Node* root = NULL;
    pthread_t threads[MAX_THREADS];
    ThreadData threadData[MAX_THREADS];

    // Fill the array with random integers
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        elements[i] = rand() % 1000; // Random numbers between 0 and 999
    }

    // Calculate the number of elements each thread will handle
    int chunkSize = MAX_ELEMENTS / MAX_THREADS;

    // Create and launch threads
    for (int i = 0; i < MAX_THREADS; i++) {
        threadData[i].root = root;
        threadData[i].elements = elements;
        threadData[i].start = i * chunkSize;
        threadData[i].end = (i == MAX_THREADS - 1) ? MAX_ELEMENTS : (i + 1) * chunkSize;

        pthread_create(&threads[i], NULL, insertElements, (void*)&threadData[i]);
    }

    // Join threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Output the in-order traversal of the binary search tree
    printf("In-Order Traversal of BST: ");
    inOrder(root);
    printf("\n");

    // Free allocated memory for the nodes (to implement if necessary)
    // Freeing logic not implemented to keep example focused on BST creation

    return 0;
}