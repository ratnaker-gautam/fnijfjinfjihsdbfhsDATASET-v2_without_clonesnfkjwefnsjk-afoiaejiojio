//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_CODES 4096

struct Node {
    char ch;
    int freq;
    int code;
    struct Node* left;
    struct Node* right;
};

struct Node* createNode(char ch, int freq) {
    struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
    newNode->ch = ch;
    newNode->freq = freq;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void encode(char* str, int n) {
    struct Node* root = NULL;
    int i;
    for(i=0; i<n; i++) {
        if(root == NULL) {
            root = createNode(str[i], 1);
        } else {
            struct Node* currNode = root;
            while(1) {
                if(str[i] == currNode->ch) {
                    currNode->freq++;
                    break;
                } else if(str[i] < currNode->ch) {
                    if(currNode->left == NULL) {
                        currNode->left = createNode(str[i], 1);
                        break;
                    } else {
                        currNode = currNode->left;
                    }
                } else {
                    if(currNode->right == NULL) {
                        currNode->right = createNode(str[i], 1);
                        break;
                    } else {
                        currNode = currNode->right;
                    }
                }
            }
        }
    }
    printf("Huffman Codes:\n");
    generateCodes(root, "", 0);
}

void generateCodes(struct Node* node, char code, int index) {
    if(node == NULL || node->freq == 0)
        return;
    if(node->left == NULL && node->right == NULL) {
        printf("%c : %s\n", node->ch, code);
    } else {
        generateCodes(node->left, code, index);
        generateCodes(node->right, code + "1", index + 1);
    }
}

int main() {
    char str[MAX_CHARS];
    int n;
    scanf("%s", str);
    n = strlen(str);
    encode(str, n);
    return 0;
}