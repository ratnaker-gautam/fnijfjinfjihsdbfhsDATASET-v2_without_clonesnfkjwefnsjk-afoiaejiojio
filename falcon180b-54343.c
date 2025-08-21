//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256
#define MAX_CODE_LEN 16

typedef struct {
    int freq;
    int code;
    int len;
    struct node *left;
    struct node *right;
} node;

void build_tree(char *str, int len, node **tree) {
    int i;
    node *cur = *tree;
    for (i = 0; i < len; i++) {
        if (str[i] == '\0') {
            cur->freq = 0;
        } else {
            cur->freq = 1;
        }
        cur->code = 0;
        cur->len = 0;
        cur->left = NULL;
        cur->right = NULL;
        cur = cur->right;
    }
}

void gen_codes(node *tree, char *code, int len) {
    if (tree == NULL) {
        return;
    }
    if (tree->left == NULL && tree->right == NULL) {
        printf("%c %s\n", tree->code, code);
        return;
    }
    gen_codes(tree->left, code, len + 1);
    gen_codes(tree->right, code, len + 1);
}

void encode(char *str, int len, node *tree) {
    char code[MAX_CODE_LEN];
    int i;
    node *cur = tree;
    while (len > 0) {
        if (str[0] == '\0') {
            printf("\n");
            break;
        }
        if (cur->left == NULL && cur->right == NULL) {
            printf("%c", cur->code);
            len--;
        } else {
            cur = cur->left;
        }
    }
}

void decode(char *str, int len, node *tree) {
    int i;
    node *cur = tree;
    while (len > 0) {
        if (str[0] == '\0') {
            printf("\n");
            break;
        }
        if (cur->left == NULL && cur->right == NULL) {
            printf("%c", cur->code);
            len--;
        } else {
            cur = cur->left;
        }
    }
}

int main() {
    char str[] = "this is an example of huffman coding";
    int len = strlen(str);
    node *tree = NULL;

    build_tree(str, len, &tree);

    printf("character frequency:\n");
    node *cur = tree;
    while (cur!= NULL) {
        printf("%c %d\n", cur->code, cur->freq);
        cur = cur->right;
    }

    printf("\nencoding:\n");
    gen_codes(tree, "", 0);

    printf("\ndecoding:\n");
    cur = tree;
    while (1) {
        decode(str, len, cur);
    }

    return 0;
}