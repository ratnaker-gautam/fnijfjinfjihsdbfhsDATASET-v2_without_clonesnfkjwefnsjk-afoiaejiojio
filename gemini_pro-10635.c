//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 256
#define MAX_TABLE_SIZE 256

typedef struct node {
    unsigned char data;
    int frequency;
    struct node *left;
    struct node *right;
} node;

typedef struct code {
    unsigned char data;
    char *code;
} code;

static node *create_node(unsigned char data, int frequency) {
    node *new_node = malloc(sizeof(node));
    if (new_node == NULL) {
        return NULL;
    }

    new_node->data = data;
    new_node->frequency = frequency;
    new_node->left = NULL;
    new_node->right = NULL;

    return new_node;
}

static int compare_nodes(const void *a, const void *b) {
    const node *node_a = a;
    const node *node_b = b;

    return node_a->frequency - node_b->frequency;
}

static node *create_huffman_tree(unsigned char *data, size_t data_length) {
    node *nodes[MAX_TABLE_SIZE];
    int node_count = 0;

    for (size_t i = 0; i < data_length; i++) {
        int index = -1;

        for (int j = 0; j < node_count; j++) {
            if (nodes[j]->data == data[i]) {
                index = j;
                break;
            }
        }

        if (index == -1) {
            nodes[node_count++] = create_node(data[i], 1);
        } else {
            nodes[index]->frequency++;
        }
    }

    qsort(nodes, node_count, sizeof(node *), compare_nodes);

    while (node_count > 1) {
        node *left = nodes[0];
        node *right = nodes[1];

        node *new_node = create_node(0, left->frequency + right->frequency);
        new_node->left = left;
        new_node->right = right;

        nodes[0] = new_node;
        nodes[1] = NULL;

        qsort(nodes, node_count, sizeof(node *), compare_nodes);
        node_count--;
    }

    return nodes[0];
}

static void generate_huffman_codes(node *tree, char *code, char *codes[MAX_TABLE_SIZE], int code_length) {
    if (tree->left == NULL && tree->right == NULL) {
        codes[tree->data] = malloc(code_length + 1);
        strcpy(codes[tree->data], code);
    } else {
        char left_code[MAX_CODE_LENGTH];
        char right_code[MAX_CODE_LENGTH];

        strcpy(left_code, code);
        strcpy(right_code, code);

        strcat(left_code, "0");
        strcat(right_code, "1");

        generate_huffman_codes(tree->left, left_code, codes, code_length + 1);
        generate_huffman_codes(tree->right, right_code, codes, code_length + 1);
    }
}

static void encode_data(unsigned char *data, size_t data_length, char *codes[MAX_TABLE_SIZE], FILE *output) {
    for (size_t i = 0; i < data_length; i++) {
        fprintf(output, "%s", codes[data[i]]);
    }
}

static void decode_data(node *tree, FILE *input, FILE *output) {
    node *current_node = tree;

    while (!feof(input)) {
        int bit = fgetc(input);

        if (bit == '0') {
            current_node = current_node->left;
        } else if (bit == '1') {
            current_node = current_node->right;
        }

        if (current_node->left == NULL && current_node->right == NULL) {
            fputc(current_node->data, output);
            current_node = tree;
        }
    }
}

static void print_codes(char *codes[MAX_TABLE_SIZE]) {
    for (int i = 0; i < MAX_TABLE_SIZE; i++) {
        if (codes[i] != NULL) {
            printf("%c: %s\n", i, codes[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        fprintf(stderr, "Error opening input file: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        fprintf(stderr, "Error opening output file: %s\n", argv[2]);
        return EXIT_FAILURE;
    }

    fseek(input_file, 0, SEEK_END);
    long input_file_size = ftell(input_file);
    rewind(input_file);

    unsigned char *data = malloc(input_file_size);
    if (data == NULL) {
        fprintf(stderr, "Error allocating memory for data\n");
        return EXIT_FAILURE;
    }

    fread(data, 1, input_file_size, input_file);

    node *tree = create_huffman_tree(data, input_file_size);

    char *codes[MAX_TABLE_SIZE];
    memset(codes, 0, sizeof(codes));

    generate_huffman_codes(tree, "", codes, 0);

    printf("Huffman Codes:\n");
    print_codes(codes);

    encode_data(data, input_file_size, codes, output_file);

    fclose(input_file);
    fclose(output_file);

    return EXIT_SUCCESS;
}