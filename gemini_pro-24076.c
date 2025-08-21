//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: scalable
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int freq;
    char ch;
    struct node *left, *right;
} node;

typedef struct heap {
    int size;
    int capacity;
    node **arr;
} heap;

heap *createHeap(int capacity) {
    heap *h = (heap *)malloc(sizeof(heap));
    h->size = 0;
    h->capacity = capacity;
    h->arr = (node **)malloc(capacity * sizeof(node *));
    return h;
}

void swapNodes(node **a, node **b) {
    node *temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(heap *h, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < h->size && h->arr[left]->freq < h->arr[smallest]->freq)
        smallest = left;

    if (right < h->size && h->arr[right]->freq < h->arr[smallest]->freq)
        smallest = right;

    if (smallest != i) {
        swapNodes(&h->arr[smallest], &h->arr[i]);
        minHeapify(h, smallest);
    }
}

int isSizeOne(heap *h) {
    return (h->size == 1);
}

node *extractMin(heap *h) {
    node *temp = h->arr[0];
    h->arr[0] = h->arr[h->size - 1];
    --h->size;
    minHeapify(h, 0);
    return temp;
}

void insertNode(heap *h, node *n) {
    ++h->size;
    int i = h->size - 1;

    while (i && n->freq < h->arr[(i - 1) / 2]->freq) {
        h->arr[i] = h->arr[(i - 1) / 2];
        i = (i - 1) / 2;
    }

    h->arr[i] = n;
}

node *buildHuffmanTree(char *text, int size) {
    node *left, *right, *top;
    heap *h = createHeap(size);

    for (int i = 0; i < size; ++i) {
        node *n = (node *)malloc(sizeof(node));
        n->ch = text[i];
        n->freq = 1;
        n->left = n->right = NULL;
        insertNode(h, n);
    }

    while (!isSizeOne(h)) {
        left = extractMin(h);
        right = extractMin(h);

        top = (node *)malloc(sizeof(node));
        top->freq = left->freq + right->freq;
        top->ch = '\0';
        top->left = left;
        top->right = right;

        insertNode(h, top);
    }

    return extractMin(h);
}

void printCodes(node *root, char *code, char *arr, int top) {
    if (root->left) {
        arr[top + 1] = '0';
        printCodes(root->left, code, arr, top + 1);
    }

    if (root->right) {
        arr[top + 1] = '1';
        printCodes(root->right, code, arr, top + 1);
    }

    if (!root->left && !root->right) {
        code[root->ch] = arr[top];
    }
}

void huffmanCodes(char *text, int size) {
    node *root = buildHuffmanTree(text, size);

    char code[size];
    memset(code, '\0', size);

    char arr[size];
    memset(arr, '\0', size);

    printCodes(root, code, arr, 0);

    printf("Character   Code\n");
    printf("-------------------\n");
    for (int i = 0; i < size; ++i)
        if (code[i] != '\0')
            printf("%c           %s\n", text[i], code + i);
}

int main() {
    char text[] = "Huffman Coding";
    int size = strlen(text);
    huffmanCodes(text, size);
    return 0;
}