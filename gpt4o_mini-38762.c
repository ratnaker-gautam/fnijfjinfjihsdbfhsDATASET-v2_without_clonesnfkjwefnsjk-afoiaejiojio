//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_HEIGHT 100
#define MAX_CHAR_COUNT 256

typedef struct TreeNode {
    char character;
    unsigned frequency;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

typedef struct PriorityQueue {
    TreeNode *nodes[MAX_CHAR_COUNT];
    int size;
} PriorityQueue;

void init_priority_queue(PriorityQueue *pq) {
    pq->size = 0;
}

int is_empty(PriorityQueue *pq) {
    return pq->size == 0;
}

void enqueue(PriorityQueue *pq, TreeNode *node) {
    pq->nodes[pq->size++] = node;
    for (int i = pq->size - 1; i > 0; i--) {
        if (pq->nodes[i]->frequency < pq->nodes[(i - 1) / 2]->frequency) {
            TreeNode *temp = pq->nodes[i];
            pq->nodes[i] = pq->nodes[(i - 1) / 2];
            pq->nodes[(i - 1) / 2] = temp;
        } else {
            break;
        }
    }
}

TreeNode *dequeue(PriorityQueue *pq) {
    if (is_empty(pq)) return NULL;
    TreeNode *root = pq->nodes[0];
    pq->nodes[0] = pq->nodes[--pq->size];
    for (int i = 0; i < pq->size / 2; ) {
        int child = 2 * i + 1;
        if (child + 1 < pq->size && pq->nodes[child + 1]->frequency < pq->nodes[child]->frequency) {
            child++;
        }
        if (pq->nodes[i]->frequency > pq->nodes[child]->frequency) {
            TreeNode *temp = pq->nodes[i];
            pq->nodes[i] = pq->nodes[child];
            pq->nodes[child] = temp;
            i = child;
        } else {
            break;
        }
    }
    return root;
}

TreeNode *create_node(char character, unsigned frequency) {
    TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));
    node->character = character;
    node->frequency = frequency;
    node->left = NULL;
    node->right = NULL;
    return node;
}

int compare_frequency(const void *a, const void *b) {
    return ((TreeNode*)a)->frequency - ((TreeNode*)b)->frequency;
}

void build_huffman_tree(PriorityQueue *pq) {
    while (pq->size > 1) {
        TreeNode *left = dequeue(pq);
        TreeNode *right = dequeue(pq);
        TreeNode *parent = create_node('\0', left->frequency + right->frequency);
        parent->left = left;
        parent->right = right;
        enqueue(pq, parent);
    }
}

void generate_huffman_codes(TreeNode *root, char *code, int depth, FILE *out) {
    if (root->left == NULL && root->right == NULL) {
        fprintf(out, "%c: %s\n", root->character, code);
        return;
    }
    if (root->left) {
        code[depth] = '0';
        generate_huffman_codes(root->left, code, depth + 1, out);
    }
    if (root->right) {
        code[depth] = '1';
        generate_huffman_codes(root->right, code, depth + 1, out);
    }
}

void free_huffman_tree(TreeNode *root) {
    if (root == NULL) return;
    free_huffman_tree(root->left);
    free_huffman_tree(root->right);
    free(root);
}

void count_character_frequencies(const char *text, unsigned *frequencies) {
    for (int i = 0; text[i] != '\0'; i++) {
        frequencies[(unsigned char)text[i]]++;
    }
}

void huffman_codes(const char *text) {
    unsigned frequencies[MAX_CHAR_COUNT] = {0};
    count_character_frequencies(text, frequencies);
    
    PriorityQueue pq;
    init_priority_queue(&pq);

    for (int i = 0; i < MAX_CHAR_COUNT; i++) {
        if (frequencies[i] > 0) {
            TreeNode *node = create_node((char)i, frequencies[i]);
            enqueue(&pq, node);
        }
    }

    build_huffman_tree(&pq);
    TreeNode *root = dequeue(&pq);
    
    char code[MAX_TREE_HEIGHT];
    FILE *out = fopen("huffman_codes.txt", "w");
    if (out == NULL) {
        perror("Failed to open output file");
        return;
    }
    generate_huffman_codes(root, code, 0, out);
    fclose(out);
    free_huffman_tree(root);
}

int main() {
    const char *text = "this is an example for huffman encoding";
    huffman_codes(text);
    printf("Huffman codes generated and saved to huffman_codes.txt\n");
    return 0;
}