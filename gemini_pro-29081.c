//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int freq;
    char data;
    struct node *left;
    struct node *right;
} node;

typedef struct heap {
    int size;
    struct node **arr;
} heap;

heap *create_heap(int max_size) {
    heap *h = (heap *)malloc(sizeof(heap));
    h->size = 0;
    h->arr = (node **)malloc(sizeof(node *) * max_size);
    return h;
}

void swap(node **a, node **b) {
    node *temp = *a;
    *a = *b;
    *b = temp;
}

void insert(heap *h, node *n) {
    int i = h->size;
    h->arr[i] = n;
    h->size++;

    while (i > 0 && h->arr[i]->freq < h->arr[(i - 1) / 2]->freq) {
        swap(&h->arr[i], &h->arr[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

node *extract_min(heap *h) {
    node *min = h->arr[0];
    h->arr[0] = h->arr[h->size - 1];
    h->size--;

    int i = 0;
    while (i < h->size) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < h->size && h->arr[left]->freq < h->arr[i]->freq) {
            swap(&h->arr[i], &h->arr[left]);
            i = left;
        } else if (right < h->size && h->arr[right]->freq < h->arr[i]->freq) {
            swap(&h->arr[i], &h->arr[right]);
            i = right;
        } else {
            break;
        }
    }

    return min;
}

node *build_huffman_tree(char *str, int len) {
    heap *h = create_heap(len);

    for (int i = 0; i < len; i++) {
        node *n = (node *)malloc(sizeof(node));
        n->freq = 0;
        n->data = str[i];
        n->left = NULL;
        n->right = NULL;
        insert(h, n);
    }

    while (h->size > 1) {
        node *left = extract_min(h);
        node *right = extract_min(h);

        node *parent = (node *)malloc(sizeof(node));
        parent->freq = left->freq + right->freq;
        parent->data = '\0';
        parent->left = left;
        parent->right = right;
        insert(h, parent);
    }

    return extract_min(h);
}

void print_huffman_code(node *root, char *code, int len) {
    if (root->left == NULL && root->right == NULL) {
        printf("%c: %s\n", root->data, code);
        return;
    }

    if (root->left != NULL) {
        int new_len = len + 1;
        char *new_code = (char *)malloc(sizeof(char) * new_len);
        strcpy(new_code, code);
        strcat(new_code, "0");
        print_huffman_code(root->left, new_code, new_len);
        free(new_code);
    }

    if (root->right != NULL) {
        int new_len = len + 1;
        char *new_code = (char *)malloc(sizeof(char) * new_len);
        strcpy(new_code, code);
        strcat(new_code, "1");
        print_huffman_code(root->right, new_code, new_len);
        free(new_code);
    }
}

int main() {
    char str[] = "abracadabra";
    int len = strlen(str);

    node *root = build_huffman_tree(str, len);

    printf("Huffman Code:\n");
    print_huffman_code(root, "", 0);

    return 0;
}