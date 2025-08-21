//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INIT_SIZE 256

typedef struct node {
    unsigned char ch;
    int freq;
    struct node *left, *right;
} node_t;

typedef struct heap {
    int size;
    node_t **nodes;
} heap_t;

node_t *new_node(unsigned char ch, int freq) {
    node_t *node = malloc(sizeof(node_t));
    node->ch = ch;
    node->freq = freq;
    node->left = NULL;
    node->right = NULL;
    return node;
}

heap_t *new_heap() {
    heap_t *heap = malloc(sizeof(heap_t));
    heap->size = 0;
    heap->nodes = malloc(sizeof(node_t *) * INIT_SIZE);
    return heap;
}

void heapify(heap_t *heap, int i) {
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    int smallest = i;
    if (l < heap->size && heap->nodes[l]->freq < heap->nodes[smallest]->freq) {
        smallest = l;
    }
    if (r < heap->size && heap->nodes[r]->freq < heap->nodes[smallest]->freq) {
        smallest = r;
    }
    if (smallest != i) {
        node_t *temp = heap->nodes[smallest];
        heap->nodes[smallest] = heap->nodes[i];
        heap->nodes[i] = temp;
        heapify(heap, smallest);
    }
}

node_t *extract_min(heap_t *heap) {
    if (heap->size == 0) {
        return NULL;
    }
    node_t *min = heap->nodes[0];
    heap->size--;
    heap->nodes[0] = heap->nodes[heap->size];
    heapify(heap, 0);
    return min;
}

void insert_node(heap_t *heap, node_t *node) {
    heap->nodes[heap->size] = node;
    heap->size++;
    int i = heap->size - 1;
    while (i > 0 && heap->nodes[(i - 1) / 2]->freq > heap->nodes[i]->freq) {
        node_t *temp = heap->nodes[(i - 1) / 2];
        heap->nodes[(i - 1) / 2] = heap->nodes[i];
        heap->nodes[i] = temp;
        i = (i - 1) / 2;
    }
}

node_t *build_tree(heap_t *heap) {
    while (heap->size > 1) {
        node_t *left = extract_min(heap);
        node_t *right = extract_min(heap);
        node_t *parent = new_node(0, left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        insert_node(heap, parent);
    }
    return extract_min(heap);
}

void print_codes(node_t *node, char *code, int code_len) {
    if (node->ch != 0) {
        printf("%c: %s\n", node->ch, code);
    } else {
        print_codes(node->left, strcat(code, "0"), code_len + 1);
        print_codes(node->right, strcat(code, "1"), code_len + 1);
    }
}

void huffman_compress(unsigned char *input, int input_len, unsigned char **output, int *output_len) {
    int freq[256] = {0};
    for (int i = 0; i < input_len; i++) {
        freq[input[i]]++;
    }

    heap_t *heap = new_heap();
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            insert_node(heap, new_node(i, freq[i]));
        }
    }

    node_t *root = build_tree(heap);
    char code[100];
    print_codes(root, code, 0);

    *output_len = 0;
    for (int i = 0; i < input_len; i++) {
        node_t *node = root;
        while (node->ch == 0) {
            if (input[i] == node->left->ch) {
                *output = realloc(*output, *output_len + 1);
                (*output)[(*output_len)++] = '0';
                node = node->left;
            } else {
                *output = realloc(*output, *output_len + 1);
                (*output)[(*output_len)++] = '1';
                node = node->right;
            }
        }
    }
}

int main() {
    unsigned char input[] = "Huffman coding is a lossless data compression algorithm.";
    int input_len = strlen(input);

    unsigned char *output = NULL;
    int output_len = 0;
    huffman_compress(input, input_len, &output, &output_len);

    printf("Compressed data:\n");
    for (int i = 0; i < output_len; i++) {
        printf("%c", output[i]);
    }
    printf("\n");

    free(output);
    return 0;
}