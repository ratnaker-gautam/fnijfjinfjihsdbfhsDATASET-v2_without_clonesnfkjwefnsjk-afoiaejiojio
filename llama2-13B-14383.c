//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 1024

struct syntax_element {
    char *name;
    char *value;
    struct syntax_element *next;
};

struct syntax_element *parse_string(char *str) {
    struct syntax_element *root = NULL;
    char *token = strtok(str, " ");

    while (token != NULL && *token != '\0') {
        struct syntax_element *el = (struct syntax_element *)malloc(sizeof(struct syntax_element));
        el->name = token;
        token = strtok(NULL, " ");

        if (token != NULL) {
            el->value = token;
            el->next = root;
            root = el;
        }
    }

    return root;
}

void print_syntax(struct syntax_element *root) {
    if (root == NULL) {
        printf("No syntax elements found\n");
        return;
    }

    printf("Syntax elements found:\n");

    struct syntax_element *current = root;
    while (current != NULL) {
        printf("  %s: %s\n", current->name, current->value);
        current = current->next;
    }
}

int main() {
    char str[] = "hello world 123";
    struct syntax_element *root = parse_string(str);
    print_syntax(root);
    return 0;
}