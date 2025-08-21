//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int frequency;
    char data;
    struct node *left;
    struct node *right;
} node;

node *create_node(int frequency, char data) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->frequency = frequency;
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

node *insert_node(node *root, node *new_node) {
    if (root == NULL) {
        root = new_node;
        return root;
    }
    if (new_node->frequency < root->frequency) {
        root->left = insert_node(root->left, new_node);
    } else {
        root->right = insert_node(root->right, new_node);
    }
    return root;
}

void encode(node *root, char *code, int code_length) {
    if (root == NULL) {
        return;
    }
    if (root->data != '\0') {
        printf("%c: %s\n", root->data, code);
        return;
    }
    encode(root->left, strcat(code, "0"), code_length + 1);
    encode(root->right, strcat(code, "1"), code_length + 1);
}

void decode(node *root, char *encoded_string) {
    node *current = root;
    int i = 0;
    while (encoded_string[i] != '\0') {
        if (encoded_string[i] == '0') {
            current = current->left;
        } else if (encoded_string[i] == '1') {
            current = current->right;
        }
        if (current->data != '\0') {
            printf("%c", current->data);
            current = root;
        }
        i++;
    }
}

int main() {
    char *string = "this is a sample string";
    int frequency[256] = {0};
    for (int i = 0; i < strlen(string); i++) {
        frequency[string[i]]++;
    }
    node *root = NULL;
    for (int i = 0; i < 256; i++) {
        if (frequency[i] > 0) {
            node *new_node = create_node(frequency[i], i);
            root = insert_node(root, new_node);
        }
    }
    char code[100];
    encode(root, code, 0);
    char encoded_string[100];
    printf("Enter the encoded string: ");
    scanf("%s", encoded_string);
    decode(root, encoded_string);
    return 0;
}