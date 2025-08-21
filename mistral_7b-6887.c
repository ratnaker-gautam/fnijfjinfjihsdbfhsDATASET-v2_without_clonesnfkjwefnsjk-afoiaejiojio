//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct PalindromeNode {
    char data;
    int index;
    struct PalindromeNode* left;
    struct PalindromeNode* right;
} PalindromeNode;

void createPalindromeTree(char* str, int start, int end, PalindromeNode** root) {
    if (start >= end) {
        *root = malloc(sizeof(PalindromeNode));
        (*root)->data = str[start];
        (*root)->index = start;
        (*root)->left = NULL;
        (*root)->right = NULL;
        return;
    }

    PalindromeNode* leftNode = NULL;
    PalindromeNode* rightNode = NULL;

    int mid = (start + end) / 2;

    createPalindromeTree(str, start, mid, &leftNode);
    createPalindromeTree(str, mid + 1, end, &rightNode);

    *root = malloc(sizeof(PalindromeNode));
    (*root)->data = str[mid];
    (*root)->index = mid;
    (*root)->left = leftNode;
    (*root)->right = rightNode;
}

int isStringAPalindrome(char* str) {
    PalindromeNode* root = NULL;
    createPalindromeTree(str, 0, strlen(str) - 1, &root);

    PalindromeNode* current = root;
    while (current && current->left != NULL) {
        if (current->left->index > current->index) {
            freeTree(root);
            return 0;
        }
        current = current->left;
    }

    freeTree(root);
    return 1;
}

void freeTree(PalindromeNode* node) {
    if (node == NULL) {
        return;
    }

    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

int main() {
    char str[100];
    printf("Enter a string: ");
    scanf("%s", str);

    if (isStringAPalindrome(str)) {
        printf("%s is a palindrome.\n", str);
    } else {
        printf("%s is not a palindrome.\n", str);
    }

    return 0;
}