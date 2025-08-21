//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_DICT_SIZE 1000000

struct Node {
    char *word;
    int freq;
    struct Node *left, *right;
};

int cmp_freq(const void *a, const void *b) {
    return ((const struct Node *)a)->freq - ((const struct Node *)b)->freq;
}

struct Node *build_tree(struct Node *root, int *dict_size, char **dict) {
    if (*dict_size == 0)
        return NULL;

    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->word = *(dict + (*dict_size - 1));
    node->freq = *(dict + (*dict_size - 1));
    (*dict_size)--;

    node->left = build_tree(root->left, dict_size, dict);
    node->right = build_tree(root->right, dict_size, dict);

    return node;
}

void free_tree(struct Node *root) {
    if (root == NULL)
        return;

    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

void encode(struct Node *root, char *data, int *dict_size, char **dict) {
    if (*dict_size == 0)
        return;

    if (*dict_size == 1) {
        data[0] = *dict[*dict_size - 1];
        return;
    }

    struct Node *node = root;
    int bit = 0;
    int i = 1;

    while (node->left!= NULL && node->right!= NULL) {
        if (node->freq > 0) {
            if (bit == 0) {
                data[0] = (char)i;
                bit = 1;
            }

            i++;
            data[1] = (char)i;
        }

        if (node->left->freq > node->right->freq)
            node = node->left;
        else
            node = node->right;
    }

    if (node->left->freq > node->right->freq) {
        data[0] = (char)i;
        bit = 1;
        node = node->left;
    } else {
        data[0] = (char)i;
        node = node->right;
    }

    if (bit == 1) {
        encode(node->left, data + 2, dict_size, dict);
        encode(node->right, data + 2, dict_size, dict);
    }
}

void decode(struct Node *root, char *data, int *dict_size, char **dict) {
    if (*dict_size == 0)
        return;

    if (*dict_size == 1) {
        printf("%s", *(dict + (*dict_size - 1)));
        (*dict_size)--;
        return;
    }

    struct Node *node = root;
    int bit = 0;
    int i = 0;

    while (node->left!= NULL && node->right!= NULL) {
        if (data[i] == (char)i) {
            if (bit == 0) {
                node = node->left;
            } else {
                node = node->right;
            }

            i++;
            bit = 1 - bit;
        } else {
            node = node->left;
        }
    }

    if (data[i] == (char)i) {
        node = node->left;
        i++;
    }

    if (bit == 1) {
        decode(node->left, data + i, dict_size, dict);
        decode(node->right, data + i, dict_size, dict);
    }
}

void compress(struct Node *root, int *dict_size, char **dict) {
    char data[2 * MAX_DICT_SIZE];
    memset(data, 0, sizeof(data));

    encode(root, data, dict_size, dict);

    FILE *fp = fopen("compressed.bin", "wb");
    fwrite(data, sizeof(char), strlen(data), fp);
    fclose(fp);
}

int main() {
    int dict_size = 0;
    char *dict = (char *)malloc(sizeof(char) * MAX_DICT_SIZE);

    struct Node *root = NULL;

    root = build_tree(root, &dict_size, &dict);

    compress(root, &dict_size, &dict);

    free_tree(root);

    free(dict);

    return 0;
}