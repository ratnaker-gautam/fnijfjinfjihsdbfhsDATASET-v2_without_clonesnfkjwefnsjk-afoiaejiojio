//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    char *data;
    struct node *left;
    struct node *right;
};

struct node *create_node(char *data) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data = strdup(data);
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

struct node *parse_expression(char *input) {
    char *token = strtok(input, " ");
    struct node *root = create_node(token);

    while ((token = strtok(NULL, " ")) != NULL) {
        if (strcmp(token, "+") == 0) {
            root->left = parse_expression(token);
        } else if (strcmp(token, "-") == 0) {
            root->right = parse_expression(token);
        } else {
            root->data = strdup(token);
        }
    }

    return root;
}

void print_expression(struct node *root) {
    if (root == NULL) {
        return;
    }

    printf("%s", root->data);

    if (root->left != NULL) {
        printf(" + ");
        print_expression(root->left);
    }

    if (root->right != NULL) {
        printf(" - ");
        print_expression(root->right);
    }
}

int main() {
    char *input = "1 + 2 - 3";
    struct node *root = parse_expression(input);
    print_expression(root);
    printf("\n");
    return 0;
}