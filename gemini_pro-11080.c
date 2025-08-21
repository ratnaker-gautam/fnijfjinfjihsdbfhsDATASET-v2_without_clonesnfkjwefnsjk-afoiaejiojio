//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int frequency;
    char character;
    struct node *left;
    struct node *right;
} node;

typedef struct heap {
    int size;
    node **array;
} heap;

heap *create_heap(int capacity) {
    heap *h = malloc(sizeof(heap));
    h->size = 0;
    h->array = malloc(sizeof(node*) * capacity);
    return h;
}

void destroy_heap(heap *h) {
    for (int i = 0; i < h->size; i++) {
        free(h->array[i]);
    }
    free(h->array);
    free(h);
}

void swap(node **a, node **b) {
    node *temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(heap *h, int i) {
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int smallest = i;
    if (left < h->size && h->array[left]->frequency < h->array[smallest]->frequency) {
        smallest = left;
    }
    if (right < h->size && h->array[right]->frequency < h->array[smallest]->frequency) {
        smallest = right;
    }
    if (smallest != i) {
        swap(&h->array[i], &h->array[smallest]);
        heapify(h, smallest);
    }
}

void build_heap(heap *h) {
    for (int i = h->size / 2 - 1; i >= 0; i--) {
        heapify(h, i);
    }
}

node *extract_min(heap *h) {
    if (h->size == 0) {
        return NULL;
    }
    node *min = h->array[0];
    h->array[0] = h->array[h->size - 1];
    h->size--;
    heapify(h, 0);
    return min;
}

void insert_node(heap *h, node *n) {
    h->array[h->size++] = n;
    build_heap(h);
}

heap *create_huffman_tree(char *message) {
    int frequency[256] = {0};
    for (int i = 0; i < strlen(message); i++) {
        frequency[message[i]]++;
    }

    heap *h = create_heap(strlen(message));
    for (int i = 0; i < 256; i++) {
        if (frequency[i] > 0) {
            node *n = malloc(sizeof(node));
            n->frequency = frequency[i];
            n->character = i;
            n->left = NULL;
            n->right = NULL;
            insert_node(h, n);
        }
    }

    while (h->size > 1) {
        node *left = extract_min(h);
        node *right = extract_min(h);
        node *parent = malloc(sizeof(node));
        parent->frequency = left->frequency + right->frequency;
        parent->character = '\0';
        parent->left = left;
        parent->right = right;
        insert_node(h, parent);
    }

    return h;
}

void print_codes(node *n, char *code) {
    if (n->left == NULL && n->right == NULL) {
        printf("%c: %s\n", n->character, code);
        return;
    }
    print_codes(n->left, strcat(code, "0"));
    print_codes(n->right, strcat(code, "1"));
}

int main() {
    char message[] = "The quick brown fox jumps over the lazy dog";
    heap *h = create_huffman_tree(message);
    print_codes(h->array[0], "");
    destroy_heap(h);
    return 0;
}