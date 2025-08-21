//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a node in the parse tree
typedef struct node {
    char *type;
    struct node *left;
    struct node *right;
} node;

// Function to create a new node
node *new_node(char *type) {
    node *n = malloc(sizeof(node));
    n->type = type;
    n->left = NULL;
    n->right = NULL;
    return n;
}

// Function to parse an expression
node *parse_expr(char *expr) {
    // Check if the expression is empty
    if (*expr == '\0') {
        return NULL;
    }

    // Check if the expression is a number
    if (isdigit(*expr)) {
        // Parse the number
        int num = 0;
        while (isdigit(*expr)) {
            num = num * 10 + (*expr - '0');
            expr++;
        }
        return new_node(strdup("number"));
    }

    // Check if the expression is a variable
    if (isalpha(*expr)) {
        // Parse the variable
        char *var = malloc(strlen(expr) + 1);
        strcpy(var, expr);
        while (isalpha(*expr)) {
            expr++;
        }
        return new_node(strdup("variable"));
    }

    // Check if the expression is an operator
    switch (*expr) {
    case '+':
        return new_node(strdup("add"));
    case '-':
        return new_node(strdup("subtract"));
    case '*':
        return new_node(strdup("multiply"));
    case '/':
        return new_node(strdup("divide"));
    default:
        return NULL;
    }
}

// Function to print the parse tree
void print_tree(node *tree) {
    if (tree == NULL) {
        return;
    }

    printf("%s", tree->type);

    if (strcmp(tree->type, "number") == 0) {
        printf(" (%d)", atoi(tree->type));
    } else if (strcmp(tree->type, "variable") == 0) {
        printf(" (%s)", tree->type);
    } else {
        printf(" (");
        print_tree(tree->left);
        printf(" %s ", tree->type);
        print_tree(tree->right);
        printf(")");
    }
}

int main() {
    // Parse the expression
    char *expr = "1 + 2 * 3";
    node *tree = parse_expr(expr);

    // Print the parse tree
    print_tree(tree);

    return 0;
}