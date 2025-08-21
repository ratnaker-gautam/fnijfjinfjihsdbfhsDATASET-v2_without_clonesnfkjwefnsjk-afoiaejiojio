//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_CHARS 256
#define NODE_COUNT (MAX_CHARS * 2 - 1)

typedef struct {
    char ch;
    int freq;
    int code;
    struct node* left;
    struct node* right;
} Node;

Node nodes[NODE_COUNT];

void init_node(Node* node, char ch, int freq, int code) {
    node->ch = ch;
    node->freq = freq;
    node->code = code;
    node->left = NULL;
    node->right = NULL;
}

int get_code(char ch) {
    for (int i = 0; i < NODE_COUNT; i++) {
        if (nodes[i].ch == ch) {
            return nodes[i].code;
        }
    }
    return -1; // character not found
}

void encode(char* text, int text_len) {
    int i;
    for (i = 0; i < MAX_CHARS; i++) {
        nodes[i].freq = 0;
    }
    for (i = 0; i < text_len; i++) {
        nodes[text[i]].freq++;
    }
    int code = 0;
    for (i = 0; i < MAX_CHARS; i++) {
        if (nodes[i].freq > 0) {
            init_node(&nodes[code], i, nodes[i].freq, code);
            code++;
        }
    }
}

void decode(char* code, int code_len, char* text) {
    int i;
    for (i = 0; i < code_len; i++) {
        int ch = get_code(code[i]);
        if (ch!= -1) {
            text[i] = ch;
        } else {
            text[i] = '?';
        }
    }
}

int main() {
    char text[] = "Huffman coding is a lossless data compression algorithm. ";
    int text_len = strlen(text);
    encode(text, text_len);
    char code[NODE_COUNT];
    int code_len = 0;
    for (int i = 0; i < NODE_COUNT; i++) {
        if (nodes[i].freq > 0) {
            code[code_len++] = nodes[i].ch;
        }
    }
    char compressed_text[NODE_COUNT];
    int compressed_len = 0;
    for (int i = 0; i < text_len; i++) {
        int ch = get_code(text[i]);
        if (ch!= -1) {
            code[code_len++] = ch;
        }
    }
    decode(code, code_len, compressed_text);
    printf("Original text: %s\n", text);
    printf("Compressed text: %s\n", compressed_text);
    return 0;
}