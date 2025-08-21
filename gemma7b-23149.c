//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEPTH 10

typedef struct Node {
    struct Node* child[MAX_DEPTH];
    char data[MAX_DEPTH];
    int depth;
} Node;

Node* parseJson(char* jsonStr) {
    Node* root = malloc(sizeof(Node));
    root->depth = 0;
    parseJsonRecursive(root, jsonStr, 0);
    return root;
}

void parseJsonRecursive(Node* node, char* jsonStr, int pos) {
    char currentChar = jsonStr[pos];
    switch (currentChar) {
        case '"':
            node->data[node->depth++] = currentChar;
            parseJsonRecursive(node, jsonStr, pos + 1);
            node->data[node->depth++] = '"';
            break;
        case '{' :
            node->data[node->depth++] = currentChar;
            parseJsonRecursive(node, jsonStr, pos + 1);
            node->data[node->depth++] = '}';
            break;
        case '[':
            node->data[node->depth++] = currentChar;
            parseJsonRecursive(node, jsonStr, pos + 1);
            node->data[node->depth++] = ']';
            break;
        case ',':
            parseJsonRecursive(node, jsonStr, pos + 1);
            break;
        default:
            node->data[node->depth++] = currentChar;
            break;
    }
}

int main() {
    char jsonStr[] = "{ \"name\": \"Donald Knuth\", \"age\": 90 }";
    Node* root = parseJson(jsonStr);
    printf("%s", root->data);
    return 0;
}