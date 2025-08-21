//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 256
#define MAX_CODE_LENGTH 16

typedef struct {
    char symbol;
    int frequency;
    int code;
    int code_length;
} HuffmanNode;

void initialize_table(HuffmanNode *table, int num_symbols) {
    for (int i = 0; i < num_symbols; i++) {
        table[i].frequency = 0;
        table[i].code = 0;
        table[i].code_length = 0;
    }
}

void build_tree(HuffmanNode *table, int num_symbols, int code_length) {
    int num_nodes = num_symbols;
    int num_leaves = num_nodes - 1;
    int num_internal_nodes = num_nodes - num_leaves;
    int internal_node_index = num_internal_nodes - 1;
    int leaf_node_index = 0;

    while (num_internal_nodes > 1) {
        int min_frequency = table[internal_node_index].frequency;
        int min_index = internal_node_index;

        for (int i = internal_node_index + 1; i < num_internal_nodes; i++) {
            if (table[i].frequency < min_frequency) {
                min_frequency = table[i].frequency;
                min_index = i;
            }
        }

        int left_frequency = table[min_index].frequency;
        int right_frequency = table[min_index + 1].frequency;
        int sum_frequency = left_frequency + right_frequency;

        table[min_index].frequency = sum_frequency;
        table[min_index].code = 0;
        table[min_index].code_length = code_length;

        if (sum_frequency > 0) {
            table[min_index].code = (table[min_index].code << 1) | 1;
        }

        num_internal_nodes--;
        internal_node_index--;

        table[num_internal_nodes + leaf_node_index].frequency = sum_frequency;
        table[num_internal_nodes + leaf_node_index].code = table[min_index].code;
        table[num_internal_nodes + leaf_node_index].code_length = code_length;

        leaf_node_index++;
    }
}

void generate_codes(HuffmanNode *table, int num_symbols) {
    for (int i = 0; i < num_symbols; i++) {
        int code = table[i].code;
        int code_length = table[i].code_length;

        for (int j = 0; j < code_length; j++) {
            printf("%d", code & 1);
            code >>= 1;
        }

        printf(" %c\n", table[i].symbol);
    }
}

int main() {
    int num_symbols = 26;
    char *symbols = "abcdefghijklmnopqrstuvwxyz";
    int symbol_length = strlen(symbols);

    HuffmanNode table[MAX_SYMBOLS];

    initialize_table(table, num_symbols);

    for (int i = 0; i < symbol_length; i++) {
        table[symbols[i] - 'a'].frequency++;
    }

    build_tree(table, num_symbols, 0);

    generate_codes(table, num_symbols);

    return 0;
}