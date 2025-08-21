//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 256
#define ASCII_SIZE 256

typedef struct node {
    int freq;
    char data;
    struct node *left, *right;
} node;

node *create_node(int freq, char data) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->freq = freq;
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

void swap_nodes(node **a, node **b) {
    node *temp = *a;
    *a = *b;
    *b = temp;
}

void min_heapify(node **heap, int size, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && heap[left]->freq < heap[smallest]->freq)
        smallest = left;

    if (right < size && heap[right]->freq < heap[smallest]->freq)
        smallest = right;

    if (smallest != i) {
        swap_nodes(&heap[i], &heap[smallest]);
        min_heapify(heap, size, smallest);
    }
}

void build_min_heap(node **heap, int size) {
    for (int i = size / 2 - 1; i >= 0; i--)
        min_heapify(heap, size, i);
}

node *extract_min(node **heap, int *size) {
    node *temp = heap[0];
    heap[0] = heap[*size - 1];
    *size = *size - 1;
    min_heapify(heap, *size, 0);
    return temp;
}

void insert_node(node **heap, int *size, node *new_node) {
    *size = *size + 1;
    heap[*size - 1] = new_node;
    int i = *size - 1;

    while (i != 0 && heap[i]->freq < heap[(i - 1) / 2]->freq) {
        swap_nodes(&heap[i], &heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void create_huffman_tree(node **heap, int *size) {
    while (*size > 1) {
        node *left = extract_min(heap, size);
        node *right = extract_min(heap, size);

        node *new_node = create_node(left->freq + right->freq, '\0');
        new_node->left = left;
        new_node->right = right;

        insert_node(heap, size, new_node);
    }
}

void print_codes(node *root, char *code, int top) {
    if (root->left) {
        code[top] = '0';
        print_codes(root->left, code, top + 1);
    }

    if (root->right) {
        code[top] = '1';
        print_codes(root->right, code, top + 1);
    }

    if (!root->left && !root->right) {
        printf("%c: %s\n", root->data, code);
    }
}

int main() {
    char text[] = "Hey there, I am an example text for Huffman coding! It's a fun and exciting way to compress data.";
    int freq[ASCII_SIZE] = {0};

    for (int i = 0; i < strlen(text); i++)
        freq[text[i]]++;

    node *heap[MAX_SIZE];
    int size = 0;

    for (int i = 0; i < ASCII_SIZE; i++)
        if (freq[i] > 0)
            insert_node(heap, &size, create_node(freq[i], (char)i));

    create_huffman_tree(heap, &size);
    char code[MAX_SIZE];

    printf("Huffman Codes:\n");
    print_codes(heap[0], code, 0);

    return 0;
}