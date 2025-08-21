//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _node {
    unsigned char ch;
    unsigned int freq;
    struct _node *left, *right;
} node_t;

typedef struct _heap {
    unsigned int size;
    node_t **nodes;
} heap_t;

node_t *create_node(unsigned char ch, unsigned int freq) {
    node_t *node = malloc(sizeof(node_t));
    if (node == NULL) {
        return NULL;
    }
    node->ch = ch;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

heap_t *create_heap(unsigned int size) {
    heap_t *heap = malloc(sizeof(heap_t));
    if (heap == NULL) {
        return NULL;
    }
    heap->size = 0;
    heap->nodes = malloc(sizeof(node_t *) * size);
    if (heap->nodes == NULL) {
        free(heap);
        return NULL;
    }
    return heap;
}

void destroy_heap(heap_t *heap) {
    for (unsigned int i = 0; i < heap->size; i++) {
        free(heap->nodes[i]);
    }
    free(heap->nodes);
    free(heap);
}

void insert_node(heap_t *heap, node_t *node) {
    heap->nodes[heap->size++] = node;
    for (unsigned int i = heap->size / 2; i > 0; i /= 2) {
        unsigned int parent = i / 2;
        if (heap->nodes[parent]->freq > heap->nodes[i]->freq) {
            node_t *temp = heap->nodes[parent];
            heap->nodes[parent] = heap->nodes[i];
            heap->nodes[i] = temp;
        } else {
            break;
        }
    }
}

node_t *remove_min_node(heap_t *heap) {
    node_t *node = heap->nodes[0];
    heap->nodes[0] = heap->nodes[heap->size - 1];
    heap->size--;
    for (unsigned int i = 1; i * 2 <= heap->size; i = i * 2) {
        unsigned int left = i * 2;
        unsigned int right = i * 2 + 1;
        unsigned int smallest = i;
        if (heap->nodes[left]->freq < heap->nodes[smallest]->freq) {
            smallest = left;
        }
        if (right < heap->size && heap->nodes[right]->freq < heap->nodes[smallest]->freq) {
            smallest = right;
        }
        if (smallest != i) {
            node_t *temp = heap->nodes[i];
            heap->nodes[i] = heap->nodes[smallest];
            heap->nodes[smallest] = temp;
        } else {
            break;
        }
    }
    return node;
}

node_t *create_huffman_tree(heap_t *heap) {
    while (heap->size > 1) {
        node_t *left = remove_min_node(heap);
        node_t *right = remove_min_node(heap);
        node_t *parent = create_node(0, left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        insert_node(heap, parent);
    }
    return remove_min_node(heap);
}

void print_codes(node_t *root, unsigned int code, unsigned int len) {
    if (root->left == NULL && root->right == NULL) {
        printf("%c: ", root->ch);
        for (unsigned int i = 0; i < len; i++) {
            printf("%u", (code >> (len - i - 1)) & 1);
        }
        printf("\n");
        return;
    }
    print_codes(root->left, code << 1, len + 1);
    print_codes(root->right, (code << 1) | 1, len + 1);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }
    unsigned int freq[256] = {0};
    while (!feof(fp)) {
        unsigned char ch = fgetc(fp);
        freq[ch]++;
    }
    fclose(fp);
    heap_t *heap = create_heap(256);
    for (unsigned int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            insert_node(heap, create_node(i, freq[i]));
        }
    }
    node_t *root = create_huffman_tree(heap);
    destroy_heap(heap);
    print_codes(root, 0, 0);
    return 0;
}