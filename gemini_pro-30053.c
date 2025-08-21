//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int freq;
    char data;
    struct node *left;
    struct node *right;
} node_t;

node_t *create_node(int freq, char data) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->freq = freq;
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

void swap_nodes(node_t **a, node_t **b) {
    node_t *temp = *a;
    *a = *b;
    *b = temp;
}

void min_heapify(node_t **arr, int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < n && arr[left]->freq < arr[smallest]->freq) {
        smallest = left;
    }
    if (right < n && arr[right]->freq < arr[smallest]->freq) {
        smallest = right;
    }
    if (smallest != i) {
        swap_nodes(&arr[i], &arr[smallest]);
        min_heapify(arr, n, smallest);
    }
}

void build_min_heap(node_t **arr, int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        min_heapify(arr, n, i);
    }
}

node_t *extract_min(node_t **arr, int *n) {
    node_t *temp = arr[0];
    arr[0] = arr[*n - 1];
    *n = *n - 1;
    min_heapify(arr, *n, 0);
    return temp;
}

void insert_node(node_t **arr, int *n, node_t *new_node) {
    *n = *n + 1;
    arr[*n - 1] = new_node;
    int i = *n - 1;
    while (i > 0 && arr[(i - 1) / 2]->freq > arr[i]->freq) {
        swap_nodes(&arr[(i - 1) / 2], &arr[i]);
        i = (i - 1) / 2;
    }
}

node_t *build_huffman_tree(char *str, int n) {
    int freq[256] = {0};
    for (int i = 0; i < n; i++) {
        freq[str[i]]++;
    }
    int size = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            size++;
        }
    }
    node_t **arr = malloc(sizeof(node_t *) * size);
    int index = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            arr[index] = create_node(freq[i], (char)i);
            index++;
        }
    }
    build_min_heap(arr, size);
    while (size > 1) {
        node_t *left = extract_min(arr, &size);
        node_t *right = extract_min(arr, &size);
        node_t *new_node = create_node(left->freq + right->freq, '\0');
        new_node->left = left;
        new_node->right = right;
        insert_node(arr, &size, new_node);
    }
    return arr[0];
}

void print_codes(node_t *root, char *code, int top) {
    if (root->left == NULL && root->right == NULL) {
        printf("%c: %s\n", root->data, code);
        return;
    }
    code[top] = '0';
    print_codes(root->left, code, top + 1);
    code[top] = '1';
    print_codes(root->right, code, top + 1);
}

void huffman_encode(char *str, int n) {
    node_t *root = build_huffman_tree(str, n);
    char code[n];
    print_codes(root, code, 0);
}

int main() {
    char str[] = "Hello World";
    int n = strlen(str);
    huffman_encode(str, n);
    return 0;
}