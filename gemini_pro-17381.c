//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256

typedef struct node {
    int freq;
    char ch;
    struct node *left;
    struct node *right;
} node;

typedef struct min_heap {
    int size;
    int capacity;
    struct node **array;
} min_heap;

min_heap *create_min_heap(int capacity) {
    min_heap *heap = (min_heap *)malloc(sizeof(min_heap));
    heap->size = 0;
    heap->capacity = capacity;
    heap->array = (struct node **)malloc(capacity * sizeof(struct node *));
    return heap;
}

struct node *create_node(int freq, char ch) {
    struct node *node = (struct node *)malloc(sizeof(struct node));
    node->freq = freq;
    node->ch = ch;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void swap_nodes(struct node **a, struct node **b) {
    struct node *temp = *a;
    *a = *b;
    *b = temp;
}

void min_heapify(min_heap *heap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < heap->size && heap->array[left]->freq < heap->array[smallest]->freq) {
        smallest = left;
    }

    if (right < heap->size && heap->array[right]->freq < heap->array[smallest]->freq) {
        smallest = right;
    }

    if (smallest != idx) {
        swap_nodes(&heap->array[smallest], &heap->array[idx]);
        min_heapify(heap, smallest);
    }
}

int is_size_one(min_heap *heap) {
    return (heap->size == 1);
}

struct node *extract_min(min_heap *heap) {
    struct node *temp = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;
    min_heapify(heap, 0);
    return temp;
}

void insert_node(min_heap *heap, struct node *node) {
    heap->size++;
    int i = heap->size - 1;
    while (i && node->freq < heap->array[(i - 1) / 2]->freq) {
        heap->array[i] = heap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap->array[i] = node;
}

void build_min_heap(min_heap *heap) {
    int n = heap->size;
    for (int i = (n - 1) / 2; i >= 0; i--) {
        min_heapify(heap, i);
    }
}

char *get_huffman_code(struct node *root, char ch, char *code) {
    if (root == NULL) {
        return NULL;
    }
    if (root->ch == ch) {
        return code;
    }
    char left_code[MAX_CHAR];
    char right_code[MAX_CHAR];
    strcpy(left_code, code);
    strcat(left_code, "0");
    strcpy(right_code, code);
    strcat(right_code, "1");

    char *left_result = get_huffman_code(root->left, ch, left_code);
    char *right_result = get_huffman_code(root->right, ch, right_code);

    if (left_result != NULL) {
        return left_result;
    }
    if (right_result != NULL) {
        return right_result;
    }
    return NULL;
}

void print_huffman_codes(struct node *root, char *code) {
    if (root == NULL) {
        return;
    }
    if (root->ch != '\0') {
        printf("%c: %s\n", root->ch, code);
    }
    char left_code[MAX_CHAR];
    char right_code[MAX_CHAR];
    strcpy(left_code, code);
    strcat(left_code, "0");
    strcpy(right_code, code);
    strcat(right_code, "1");

    print_huffman_codes(root->left, left_code);
    print_huffman_codes(root->right, right_code);
}

void build_huffman_tree(char *text, int text_size) {
    int freq[MAX_CHAR];
    for (int i = 0; i < MAX_CHAR; i++) {
        freq[i] = 0;
    }
    for (int i = 0; i < text_size; i++) {
        freq[text[i]]++;
    }

    min_heap *heap = create_min_heap(MAX_CHAR);

    for (int i = 0; i < MAX_CHAR; i++) {
        if (freq[i] > 0) {
            struct node *node = create_node(freq[i], i);
            insert_node(heap, node);
        }
    }

    build_min_heap(heap);

    while (!is_size_one(heap)) {
        struct node *left = extract_min(heap);
        struct node *right = extract_min(heap);

        struct node *parent = create_node(left->freq + right->freq, '\0');
        parent->left = left;
        parent->right = right;

        insert_node(heap, parent);
    }

    struct node *root = extract_min(heap);

    char code[MAX_CHAR];
    for (int i = 0; i < MAX_CHAR; i++) {
        code[i] = '\0';
    }

    print_huffman_codes(root, code);
}

int main() {
    char text[] = "Huffman coding is a lossless data compression algorithm.";
    int text_size = strlen(text);

    build_huffman_tree(text, text_size);

    return 0;
}