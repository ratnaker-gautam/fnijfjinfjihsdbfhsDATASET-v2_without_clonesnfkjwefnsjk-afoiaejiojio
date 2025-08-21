//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <stdbool.h>

typedef struct {
    char ch;
    int freq;
    struct node *left;
    struct node *right;
} node;

void build_tree(node **tree, int count, char *str, int *freq) {
    int i;
    for (i = 0; i < count; i++) {
        freq[i] = 0;
    }
    for (i = 0; i < strlen(str); i++) {
        freq[(int)str[i]]++;
    }
    for (i = 0; i < count; i++) {
        if (freq[i] > 0) {
            node *newnode = (node *)malloc(sizeof(node));
            newnode->ch = (char)i;
            newnode->freq = freq[i];
            newnode->left = NULL;
            newnode->right = NULL;
            *tree = newnode;
        }
    }
}

void encode_message(node *tree, char *str, FILE *fp) {
    node *curr = tree;
    int i;
    for (i = 0; i < strlen(str); i++) {
        if (isalpha(str[i])) {
            if (str[i] == 'a' || str[i] == 'A') {
                fprintf(fp, "0");
            } else if (str[i] == 'b' || str[i] == 'B') {
                fprintf(fp, "1");
            }
        } else {
            fprintf(fp, "%c", str[i]);
        }
    }
}

void decode_message(node *tree, FILE *fp) {
    char ch;
    node *curr = tree;
    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            if (ch == '0') {
                curr = curr->left;
            } else if (ch == '1') {
                curr = curr->right;
            }
        } else {
            printf("%c", ch);
        }
    }
}

int main() {
    char *message = "Huffman coding is a lossless data compression algorithm.";
    int message_len = strlen(message);
    int i;
    int freq[256] = {0};
    node *tree = NULL;
    build_tree(&tree, 256, message, freq);
    encode_message(tree, message, stdout);
    printf("\n");
    rewind(stdout);
    decode_message(tree, stdin);
    return 0;
}