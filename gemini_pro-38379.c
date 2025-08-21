//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256

typedef struct node {
    int freq;
    char data;
    struct node *left;
    struct node *right;
} node;

node *create_node(char data, int freq) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = data;
    new_node->freq = freq;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

void swap_nodes(node **a, node **b) {
    node *temp = *a;
    *a = *b;
    *b = temp;
}

void min_heapify(node **arr, int i, int size) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && arr[left]->freq < arr[smallest]->freq) {
        smallest = left;
    }

    if (right < size && arr[right]->freq < arr[smallest]->freq) {
        smallest = right;
    }

    if (smallest != i) {
        swap_nodes(&arr[i], &arr[smallest]);
        min_heapify(arr, smallest, size);
    }
}

void build_min_heap(node **arr, int size) {
    for (int i = size / 2 - 1; i >= 0; i--) {
        min_heapify(arr, i, size);
    }
}

node *extract_min(node **arr, int *size) {
    node *min_node = arr[0];
    arr[0] = arr[*size - 1];
    *size = *size - 1;
    min_heapify(arr, 0, *size);
    return min_node;
}

void insert_node(node **arr, node *new_node, int *size) {
    arr[*size] = new_node;
    *size = *size + 1;
    int i = *size - 1;
    while (i > 0 && arr[(i - 1) / 2]->freq > arr[i]->freq) {
        swap_nodes(&arr[i], &arr[(i - 1) / 2]);
        i = (i - 1) / 2;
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

void huffman_codes(char *data, int len) {
    int freq[MAX_CHAR];
    memset(freq, 0, sizeof(freq));

    for (int i = 0; i < len; i++) {
        freq[data[i]]++;
    }

    int size = 0;
    node *arr[MAX_CHAR];

    for (int i = 0; i < MAX_CHAR; i++) {
        if (freq[i]) {
            insert_node(arr, create_node(i, freq[i]), &size);
        }
    }

    build_min_heap(arr, size);

    while (size > 1) {
        node *left = extract_min(arr, &size);
        node *right = extract_min(arr, &size);

        node *new_node = create_node(' ', left->freq + right->freq);
        new_node->left = left;
        new_node->right = right;

        insert_node(arr, new_node, &size);
    }

    char code[MAX_CHAR];
    print_codes(arr[0], code, 0);
}

int main() {
    char data[] = "abracadabra";
    int len = strlen(data);

    huffman_codes(data, len);

    return 0;
}