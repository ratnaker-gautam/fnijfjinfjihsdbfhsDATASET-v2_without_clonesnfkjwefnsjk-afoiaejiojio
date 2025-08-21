//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int frequency;
    struct node *left;
    struct node *right;
} node;

typedef struct {
    node *root;
    int size;
} tree;

typedef struct {
    int word_length;
    int bit_length;
    int code;
} code;

int compare_frequency(const void *a, const void *b) {
    node *node1 = *(node **)a;
    node *node2 = *(node **)b;
    return node1->frequency - node2->frequency;
}

void free_node(node *node) {
    free(node->word);
    free(node);
}

void free_tree(tree *tree) {
    if (tree == NULL) {
        return;
    }
    free_node(tree->root);
    free(tree);
}

void build_tree(tree *tree, int *frequency, int size) {
    tree->root = malloc(sizeof(node));
    if (tree->root == NULL) {
        fprintf(stderr, "Memory error\n");
        exit(1);
    }
    tree->size = size;
    node *p = tree->root;
    p->left = NULL;
    p->right = NULL;
    p->frequency = frequency[0];
    for (int i = 1; i < size; i++) {
        node *q = malloc(sizeof(node));
        if (q == NULL) {
            fprintf(stderr, "Memory error\n");
            exit(1);
        }
        q->left = NULL;
        q->right = NULL;
        q->frequency = frequency[i];
        if (p->frequency > q->frequency) {
            p->left = q;
        } else {
            p->right = q;
        }
        p = q;
    }
}

void print_tree(tree *tree) {
    if (tree == NULL) {
        return;
    }
    print_tree(tree->root->left);
    printf("%s, frequency %d\n", tree->root->word, tree->root->frequency);
    print_tree(tree->root->right);
}

void build_code_table(tree *tree) {
    code code_table[MAX_WORD_LENGTH];
    memset(code_table, 0, sizeof(code_table));
    build_code_table_helper(tree->root, code_table, 0);
}

void build_code_table_helper(node *node, code *code_table, int bit_length) {
    if (node == NULL) {
        return;
    }
    if (node->left == NULL && node->right == NULL) {
        code code = {0, bit_length, 0};
        code_table[node->word[0] - 'a'] = code;
        return;
    }
    if (node->left == NULL) {
        build_code_table_helper(node->right, code_table, bit_length + 1);
    } else {
        build_code_table_helper(node->left, code_table, bit_length + 1);
    }
}

void generate_code(tree *tree, char *input_str, code *code_table, char *output_str, int *code_length) {
    int bit_length = 0;
    int index = 0;
    int length = strlen(input_str);
    int i = 0;
    while (i < length) {
        if (code_table[input_str[i] - 'a'].word_length > bit_length) {
            bit_length = code_table[input_str[i] - 'a'].word_length;
        }
        code *current_code = &code_table[input_str[i] - 'a'];
        int j = i + 1;
        while (j < length && current_code->word_length == bit_length) {
            if (input_str[j] == current_code->code) {
                j++;
            } else {
                code *next_code = &code_table[input_str[j] - 'a'];
                while (current_code->code!= next_code->code) {
                    bit_length++;
                    current_code = next_code;
                    next_code = &code_table[next_code->code - 'a'];
                }
                index += current_code->bit_length + 1;
                output_str[index] = current_code->code + 'a';
                i = j;
            }
            j++;
        }
        i = j;
    }
    while (bit_length > 0) {
        output_str[index] = bit_length + '0';
        bit_length--;
        index++;
    }
    *code_length = index;
}

int main() {
    int frequency[MAX_WORD_LENGTH];
    memset(frequency, 0, sizeof(frequency));
    frequency[0] = 1;
    char input_str[] = "abacabad";
    tree tree;
    tree.root = NULL;
    build_tree(&tree, frequency, 1);
    print_tree(&tree);
    code code_table[MAX_WORD_LENGTH];
    memset(code_table, 0, sizeof(code_table));
    build_code_table(&tree);
    char output_str[MAX_WORD_LENGTH];
    int code_length = 0;
    generate_code(&tree, input_str, code_table, output_str, &code_length);
    printf("The output string is: %s\n", output_str);
    printf("The length of the output string is: %d\n", code_length);
    free_tree(&tree);
    return 0;
}