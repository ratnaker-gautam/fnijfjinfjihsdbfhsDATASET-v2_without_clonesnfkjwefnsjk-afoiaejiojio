//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 2048
#define MAX_INDENT 4

typedef struct node_t {
    char *text;
    struct node_t *next;
} node_t;

node_t *parse_html(char *html) {
    node_t *root = NULL;
    char *token = NULL;
    char *text = NULL;

    while (html != NULL && *html != '\0') {
        if (*html == '<') {
            token = html;
            while (*html != '>' && *html != '\0') {
                html++;
            }
            if (*html == '>') {
                text = token;
                token = NULL;
                parse_node(&root, text);
                text = NULL;
            }
        } else {
            text = html;
        }
        html++;
    }
    return root;
}

void parse_node(node_t **root, char *text) {
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->text = text;
    new_node->next = *root;
    *root = new_node;

    char *token = strtok(text, " ");
    while (token != NULL && token != text) {
        if (*token == '<') {
            parse_node(&new_node->next, token);
        } else {
            new_node->next->text = token;
        }
        token = strtok(NULL, " ");
    }
}

void print_html(node_t *root) {
    if (root == NULL) {
        return;
    }

    printf("<html>\n");
    print_node(root, "");
    printf("</html>\n");

    node_t *current = root;
    while (current != NULL) {
        print_node(current, "");
        current = current->next;
    }
}

void print_node(node_t *node, char *indent) {
    if (node == NULL) {
        return;
    }

    printf("%s%s", indent, node->text);

    if (node->next != NULL) {
        print_node(node->next, indent + MAX_INDENT);
    }
}

int main() {
    char *html = "<html><body><p>Hello <b>World</b>!</p><ul><li>Item 1</li><li>Item 2</li></ul></body></html>";
    node_t *root = parse_html(html);
    print_html(root);
    return 0;
}