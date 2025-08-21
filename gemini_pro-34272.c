//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The heart-shaped declaration
struct Node {
    char data;
    struct Node *left;
    struct Node *right;
};

// The rose-tinted parser
struct Node *parse(char *str) {
    int len = strlen(str);
    char *p = str;
    struct Node *root = NULL;

    while (*p) {
        struct Node *n = malloc(sizeof(struct Node));
        n->data = *p++;
        n->left = n->right = NULL;

        if (root == NULL) {
            root = n;
        } else {
            struct Node *curr = root;
            while (1) {
                if (*p == curr->data) {
                    break;
                } else if (*p < curr->data) {
                    if (curr->left == NULL) {
                        curr->left = n;
                        break;
                    } else {
                        curr = curr->left;
                    }
                } else {
                    if (curr->right == NULL) {
                        curr->right = n;
                        break;
                    } else {
                        curr = curr->right;
                    }
                }
            }
        }
    }

    return root;
}

// The bittersweet printer
void print(struct Node *root) {
    if (root == NULL) {
        return;
    }

    printf("%c ", root->data);
    print(root->left);
    print(root->right);
}

int main() {
    char *love = "Love is a beautiful thing.";

    struct Node *tree = parse(love);
    print(tree);

    return 0;
}