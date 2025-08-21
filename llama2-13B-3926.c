//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 80
#define MAX_INDENT 4

typedef struct node_t {
    char *text;
    struct node_t *next;
} node_t;

node_t *parse_html(const char *html) {
    node_t *root = NULL;
    char *token = NULL;

    while (1) {
        token = strtok(html, " \t\n");
        if (token == NULL) break;

        if (*token == '<') {
            node_t *node = malloc(sizeof(node_t));
            node->text = token;
            node->next = root;
            root = node;
        } else {
            node_t *node = root;
            while (node->next != NULL && node->next->text != token) {
                node = node->next;
            }
            if (node->next == NULL || node->next->text != token) {
                node->next = malloc(sizeof(node_t));
                node->next->text = token;
            }
        }
    }

    return root;
}

void format_html(node_t *root) {
    node_t *current = root;

    while (current != NULL) {
        if (current->next != NULL) {
            if (strcmp(current->text, "}") == 0) {
                current->next = current->next->next;
            } else if (strcmp(current->text, "<") == 0) {
                current->next = current->next->next->next;
            }
        }

        if (current->text[0] == '/') {
            current->next = current->next->next;
        }

        current = current->next;
    }
}

void print_html(node_t *root) {
    node_t *current = root;

    while (current != NULL) {
        printf("%s", current->text);

        if (current->next != NULL) {
            printf(" ");
        }

        current = current->next;
    }

    printf("\n");
}

int main() {
    char html[] = "<html><body><p>Hello world!</p><div>This is a paragraph.</div><table><tr><td>Cell 1</td><td>Cell 2</td></tr></table><script>console.log('Hello world!');</script></body></html>";

    node_t *root = parse_html(html);
    format_html(root);
    print_html(root);

    return 0;
}