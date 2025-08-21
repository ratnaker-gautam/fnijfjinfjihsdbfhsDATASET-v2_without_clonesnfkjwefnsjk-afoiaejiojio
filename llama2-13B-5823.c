//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEPTH 5
#define MAX_LEN 100

typedef struct node {
    char str[MAX_LEN];
    int len;
    struct node* next;
} node_t;

node_t* generate_tree(char* str, int depth) {
    if (depth == 0) {
        return NULL;
    }

    if (str[0] == '(') {
        node_t* node = malloc(sizeof(node_t));
        node->str[0] = '(';
        node->len = 1;
        node->next = generate_tree(str + 1, depth - 1);
        return node;
    } else if (str[0] == ')' && depth > 0) {
        node_t* node = malloc(sizeof(node_t));
        node->str[0] = ')';
        node->len = 1;
        node->next = NULL;
        return node;
    } else {
        node_t* node = malloc(sizeof(node_t));
        node->str[0] = str[0];
        node->len = 1;
        node->next = NULL;
        return node;
    }
}

int main() {
    char str[] = "((a(b(c(d)))e)f)g)h)i)j)k)l)m)n)o)p)q)r)s)t)u)v)w)x)y)z)";
    node_t* root = generate_tree(str, MAX_DEPTH);
    print_tree(root);
    return 0;
}

void print_tree(node_t* node) {
    if (node == NULL) {
        return;
    }

    printf("%s", node->str);

    if (node->next != NULL) {
        print_tree(node->next);
    }
}