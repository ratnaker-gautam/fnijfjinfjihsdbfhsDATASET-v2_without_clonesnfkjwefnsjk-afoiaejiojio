//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: post-apocalyptic
// Welcome to the wasteland of Huffman!

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define NULL ((void *)0)

// Our post-apocalyptic survivor: the Huffman Node
typedef struct node {
    char ch;
    int freq;
    struct node *left;
    struct node *right;
} node_t;

// Char vs frequency map, because we're scavenging for info
typedef struct {
    char ch;
    int freq;
} freq_map_t;

// Our trusty Min Heap
typedef struct min_heap {
    node_t **arr;
    int size;
    int capacity;
} min_heap_t;

// Let's define some operations for our trusty helper, the heap
min_heap_t *min_heap_create(int capacity) {
    min_heap_t *heap = malloc(sizeof(min_heap_t));
    heap->arr = malloc(sizeof(node_t *) * capacity);
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void min_heap_destroy(min_heap_t *heap) {
    free(heap->arr);
    free(heap);
}

void swap_nodes(node_t **a, node_t **b) {
    node_t *temp = *a;
    *a = *b;
    *b = temp;
}

void min_heapify(min_heap_t *heap, int index) {
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    int smallest = index;

    if (left < heap->size && heap->arr[left]->freq < heap->arr[smallest]->freq)
        smallest = left;

    if (right < heap->size && heap->arr[right]->freq < heap->arr[smallest]->freq)
        smallest = right;

    if (smallest != index) {
        swap_nodes(&heap->arr[smallest], &heap->arr[index]);
        min_heapify(heap, smallest);
    }
}

void build_min_heap(min_heap_t *heap) {
    for (int i = heap->size / 2 - 1; i >= 0; i--)
        min_heapify(heap, i);
}

node_t *extract_min(min_heap_t *heap) {
    if (heap->size <= 0)
        return NULL;

    node_t *min = heap->arr[0];
    heap->arr[0] = heap->arr[heap->size - 1];
    heap->size--;

    min_heapify(heap, 0);
    return min;
}

void insert_min_heap(min_heap_t *heap, node_t *node) {
    if (heap->size == heap->capacity)
        return;

    heap->arr[heap->size++] = node;
    build_min_heap(heap);
}

// Time to decode the radio transmissions!
typedef struct {
    char *code;
    int size;
} huffman_code_t;

// Encoding our survivor's message
huffman_code_t *encode(char *message) {
    int char_freq[256] = { 0 };
    int num_chars = 0;

    // Count the frequency of each character
    for (int i = 0; message[i]; i++) {
        char_freq[message[i]]++;
        num_chars++;
    }

    // Build our Min Heap
    min_heap_t *heap = min_heap_create(num_chars);
    for (int i = 0; i < 256; i++) {
        if (char_freq[i]) {
            node_t *node = malloc(sizeof(node_t));
            node->ch = i;
            node->freq = char_freq[i];
            node->left = NULL;
            node->right = NULL;

            insert_min_heap(heap, node);
        }
    }

    // Build Huffman Tree
    while (heap->size > 1) {
        node_t *left = extract_min(heap);
        node_t *right = extract_min(heap);

        node_t *parent = malloc(sizeof(node_t));
        parent->ch = '_';
        parent->freq = left->freq + right->freq;
        parent->left = left;
        parent->right = right;

        insert_min_heap(heap, parent);
    }

    // Create Huffman Codes
    node_t *root = extract_min(heap);
    min_heap_destroy(heap);

    huffman_code_t *codes = malloc(sizeof(huffman_code_t) * num_chars);
    for (int i = 0; i < num_chars; i++)
        codes[i].code = NULL;

    encode_helper(root, "", codes);

    // Free Huffman Tree
    free_tree(root);

    return codes;
}

// Helper function for encoding
void encode_helper(node_t *root, char *code, huffman_code_t *codes) {
    if (!root)
        return;

    if (!root->left && !root->right) {
        huffman_code_t *curr = &codes[root->ch];
        curr->code = malloc(strlen(code) + 1);
        strcpy(curr->code, code);
        curr->size = strlen(code);
        return;
    }

    encode_helper(root->left, strcat(code, "0"), codes);
    encode_helper(root->right, strcat(code, "1"), codes);
}

// Decoding our survivor's message
char *decode(huffman_code_t *codes, char *encoded_message) {
    int encoded_len = strlen(encoded_message);
    char *decoded_message = malloc(encoded_len + 1);
    int index = 0;

    node_t *root = malloc(sizeof(node_t));
    root->ch = '_';
    root->freq = 0;
    root->left = NULL;
    root->right = NULL;

    for (int i = 0; i < encoded_len; i++) {
        node_t *curr = root;
        while (curr->left && curr->right) {
            if (encoded_message[i] == '0')
                curr = curr->left;
            else
                curr = curr->right;
        }

        decoded_message[index++] = curr->ch;
        if (decoded_message[index - 1] == '_') {
            free(decoded_message);
            free_tree(root);
            return NULL;
        }
    }

    decoded_message[index] = '\0';
    free_tree(root);
    return decoded_message;
}

// Freeing our brave survivor (Huffman Tree)
void free_tree(node_t *root) {
    if (!root)
        return;

    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

// Test our code with a message from the survivor
int main() {
    char *message = "Survivors, gather at the radio tower. Help is on the way!";

    // Encode the message
    huffman_code_t *codes = encode(message);

    // Create the encoded message
    int encoded_len = 0;
    for (int i = 0; i < strlen(message); i++)
        encoded_len += codes[message[i]].size;

    char *encoded_message = malloc(encoded_len + 1);
    strcpy(encoded_message, "");

    for (int i = 0; i < strlen(message); i++)
        strcat(encoded_message, codes[message[i]].code);

    printf("Encoded message: %s\n", encoded_message);

    // Decode the message
    char *decoded_message = decode(codes, encoded_message);

    // Free allocated memory
    for (int i = 0; i < strlen(message); i++)
        free(codes[i].code);

    free(codes);
    free(encoded_message);
    free(decoded_message);

    return 0;
}