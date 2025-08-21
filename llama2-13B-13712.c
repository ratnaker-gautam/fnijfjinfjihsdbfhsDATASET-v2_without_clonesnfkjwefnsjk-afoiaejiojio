//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_HTML_LENGTH 10000
#define MAX_INDENT 8

typedef struct node_t {
    char *text;
    struct node_t *prev;
    struct node_t *next;
} node_t;

node_t *parse_html(char *html) {
    node_t *root = NULL;
    node_t *current = NULL;
    char *token = NULL;

    // Parse HTML into a tree structure
    while (html && (token = strtok(html, "<")) != NULL) {
        if (strcmp(token, "<html") == 0) {
            root = current = (node_t *) malloc(sizeof(node_t));
            current->text = token;
            current->prev = NULL;
            current->next = NULL;
        } else if (strcmp(token, "<head") == 0) {
            current->text = token;
            current->prev = root;
            current->next = NULL;
            root = current;
        } else if (strcmp(token, "<body") == 0) {
            current->text = token;
            current->prev = root;
            current->next = NULL;
            root = current;
        } else if (strcmp(token, "<p") == 0) {
            current->text = token;
            current->prev = current->next;
            current->next = NULL;
            if (current->prev) {
                current->prev->next = current;
            } else {
                root = current;
            }
        } else if (strcmp(token, "</p") == 0) {
            current->text = token;
            current->prev->next = current->next;
            current->next = NULL;
        } else if (strcmp(token, "</body") == 0) {
            current->text = token;
            current->prev->next = NULL;
            root = current->prev;
        } else if (strcmp(token, "</html") == 0) {
            current->text = token;
            root = current->prev;
        }
    }

    return root;
}

void pretty_print_html(node_t *html) {
    node_t *current = html;

    // Indent the HTML tree
    while (current != NULL) {
        int indent = 0;
        for (node_t *prev = current->prev; prev != NULL; prev = prev->prev) {
            indent += prev->text ? strlen(prev->text) : 0;
        }
        for (int i = 0; i < indent; i++) {
            printf("    ");
        }
        printf("%s", current->text);
        current = current->next;
    }
}

int main() {
    char html[] = "<html><head><title>My HTML Page</title></head><body><p>This is a sample HTML page.</p><p>With nested tags.</p></body></html>";
    node_t *html_tree = parse_html(html);
    pretty_print_html(html_tree);
    return 0;
}