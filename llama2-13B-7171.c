//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_LENGTH 1024
#define MAX_DEPTH 10

typedef struct node_t {
    char *name;
    char *value;
    struct node_t *next;
} node_t;

node_t *parse_expression(const char *expression) {
    node_t *root = NULL;
    char *token = NULL;
    char *save_ptr = NULL;

    while (1) {
        token = strtok_r(expression, " ", &save_ptr);
        if (token == NULL) {
            break;
        }

        if (strcmp(token, "") == 0) {
            continue;
        }

        node_t *new_node = malloc(sizeof(node_t));
        new_node->name = token;
        new_node->value = NULL;

        if (root == NULL) {
            root = new_node;
        } else {
            new_node->next = root;
            root = new_node;
        }

        expression = NULL;
    }

    return root;
}

int main() {
    node_t *root = parse_expression("a + b * c / d - e");
    print_node(root);

    return 0;
}

void print_node(node_t *node) {
    if (node == NULL) {
        return;
    }

    printf("%s: %s\n", node->name, node->value);

    if (node->next != NULL) {
        print_node(node->next);
    }
}