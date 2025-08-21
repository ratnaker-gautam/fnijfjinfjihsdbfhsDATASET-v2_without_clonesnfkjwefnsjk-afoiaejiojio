//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    unsigned char c;
    unsigned int freq;
    struct node *left, *right;
} node_t;

typedef struct huff_coder {
    node_t *root;
    unsigned char *code_table;
    unsigned int code_table_size;
} huff_coder_t;

huff_coder_t *huff_coder_init(unsigned char *s, unsigned int len) {
    unsigned int freq[256] = {0};
    for (unsigned int i = 0; i < len; i++) {
        freq[s[i]]++;
    }

    node_t *nodes[256];
    for (unsigned int i = 0; i < 256; i++) {
        if (freq[i] == 0) {
            continue;
        }
        nodes[i] = malloc(sizeof(node_t));
        nodes[i]->c = i;
        nodes[i]->freq = freq[i];
        nodes[i]->left = nodes[i]->right = NULL;
    }

    unsigned int num_nodes = 0;
    for (unsigned int i = 0; i < 256; i++) {
        if (nodes[i] != NULL) {
            num_nodes++;
        }
    }

    while (num_nodes > 1) {
        node_t *n1 = NULL, *n2 = NULL;
        for (unsigned int i = 0; i < 256; i++) {
            if (nodes[i] != NULL) {
                if (n1 == NULL || nodes[i]->freq < n1->freq) {
                    n1 = nodes[i];
                }
            }
        }
        for (unsigned int i = 0; i < 256; i++) {
            if (nodes[i] != NULL && nodes[i] != n1) {
                if (n2 == NULL || nodes[i]->freq < n2->freq) {
                    n2 = nodes[i];
                }
            }
        }

        node_t *new_node = malloc(sizeof(node_t));
        new_node->c = 0;
        new_node->freq = n1->freq + n2->freq;
        new_node->left = n1;
        new_node->right = n2;

        nodes[n1->c] = NULL;
        nodes[n2->c] = NULL;
        nodes[new_node->c] = new_node;
        num_nodes--;
    }

    huff_coder_t *hc = malloc(sizeof(huff_coder_t));
    hc->root = nodes[0];

    hc->code_table_size = 0;
    for (unsigned int i = 0; i < 256; i++) {
        if (nodes[i] != NULL) {
            hc->code_table_size++;
        }
    }

    hc->code_table = malloc(hc->code_table_size * sizeof(unsigned char));

    unsigned char code[256] = {0};
    unsigned int code_len = 0;
    huff_coder_build_code_table(hc, hc->root, code, code_len);

    return hc;
}

void huff_coder_build_code_table(huff_coder_t *hc, node_t *node, unsigned char *code, unsigned int code_len) {
    if (node->left == NULL && node->right == NULL) {
        hc->code_table[hc->code_table_size - 1] = code_len;
        memcpy(&hc->code_table[hc->code_table_size - code_len], code, code_len);
        hc->code_table_size--;
        return;
    }

    code[code_len] = 0;
    huff_coder_build_code_table(hc, node->left, code, code_len + 1);
    code[code_len] = 1;
    huff_coder_build_code_table(hc, node->right, code, code_len + 1);
}

void huff_coder_encode(huff_coder_t *hc, unsigned char *s, unsigned int len, unsigned char **out, unsigned int *out_len) {
    unsigned int out_size = len * hc->code_table_size;
    *out = malloc(out_size);

    unsigned int out_pos = 0;
    for (unsigned int i = 0; i < len; i++) {
        unsigned char *code = &hc->code_table[s[i] * hc->code_table_size];
        unsigned int code_len = hc->code_table[s[i] * hc->code_table_size - 1];
        for (unsigned int j = 0; j < code_len; j++) {
            (*out)[out_pos++] = code[j];
        }
    }

    *out_len = out_size;
}

void huff_coder_decode(huff_coder_t *hc, unsigned char *s, unsigned int len, unsigned char **out, unsigned int *out_len) {
    unsigned int out_size = len;
    *out = malloc(out_size);

    node_t *node = hc->root;
    unsigned int out_pos = 0;
    for (unsigned int i = 0; i < len; i++) {
        if (s[i] == 0) {
            node = node->left;
        } else {
            node = node->right;
        }

        if (node->left == NULL && node->right == NULL) {
            (*out)[out_pos++] = node->c;
            node = hc->root;
        }
    }

    *out_len = out_size;
}

void huff_coder_free(huff_coder_t *hc) {
    huff_coder_free_tree(hc->root);
    free(hc->code_table);
    free(hc);
}

void huff_coder_free_tree(node_t *node) {
    if (node == NULL) {
        return;
    }

    huff_coder_free_tree(node->left);
    huff_coder_free_tree(node->right);
    free(node);
}

int main() {
    unsigned char s[] = "Hello world!";
    unsigned int len = strlen(s);

    huff_coder_t *hc = huff_coder_init(s, len);

    unsigned char *encoded;
    unsigned int encoded_len;
    huff_coder_encode(hc, s, len, &encoded, &encoded_len);

    printf("Encoded: %s\n", encoded);

    unsigned char *decoded;
    unsigned int decoded_len;
    huff_coder_decode(hc, encoded, encoded_len, &decoded, &decoded_len);

    printf("Decoded: %s\n", decoded);

    huff_coder_free(hc);

    return 0;
}