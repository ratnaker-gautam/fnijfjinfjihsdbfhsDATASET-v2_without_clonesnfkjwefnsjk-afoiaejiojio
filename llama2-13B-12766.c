//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_HEAP_SIZE 1000
#define MAX_STR_LEN 100

typedef struct node {
    int data;
    struct node *left, *right;
} Node;

typedef struct heap {
    Node *root;
    int size;
} Heap;

void init_heap(Heap *h) {
    h->root = NULL;
    h->size = 0;
}

void insert_node(Heap *h, int data) {
    Node *n = malloc(sizeof(Node));
    n->data = data;
    n->left = n->right = NULL;

    if (h->size == MAX_HEAP_SIZE) {
        printf("Heap overflow! Not inserting node with value %d\n", data);
        return;
    }

    if (h->root == NULL) {
        h->root = n;
    } else {
        insert_node_into_heap(h, n);
    }

    h->size++;
}

void insert_node_into_heap(Heap *h, Node *n) {
    int parent_index = -1;
    int left_index = 0;
    int right_index = 1;
    int largest = -1;

    while (left_index <= right_index) {
        int child_index = (left_index + right_index) / 2;

        if (n->data > h->root->data) {
            parent_index = child_index;
            largest = n->data;
        } else if (n->data < h->root->data) {
            right_index = child_index;
        } else {
            return; // duplicate node, do nothing
        }

        if (child_index == 0) {
            h->root->left = n;
        } else if (child_index == 1) {
            h->root->right = n;
        } else {
            h->root->left = n->left;
            h->root->right = n->right;
        }

        h->root = n;
        n = h->root;
    }
}

void print_heap(Heap *h) {
    if (h->size == 0) {
        printf("Heap is empty\n");
        return;
    }

    printf("Heap: ");
    print_node(h->root);
    printf("\n");

    return;
}

void print_node(Node *n) {
    if (n == NULL) {
        return;
    }

    printf("%d ", n->data);

    if (n->left != NULL) {
        print_node(n->left);
    }

    if (n->right != NULL) {
        print_node(n->right);
    }

    return;
}

int main() {
    Heap *h = malloc(sizeof(Heap));
    init_heap(h);

    int i;
    for (i = 0; i < 10; i++) {
        int data = (rand() % 100) - 50;
        insert_node(h, data);
    }

    print_heap(h);

    return 0;
}