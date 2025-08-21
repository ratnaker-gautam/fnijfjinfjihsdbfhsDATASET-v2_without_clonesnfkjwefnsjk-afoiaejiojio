//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 80
#define MAX_INDENT 4

struct node {
    char *text;
    struct node *next;
};

struct node *beautify(char *html) {
    struct node *root = NULL;
    char *token = strtok(html, "<");

    while (token != NULL) {
        struct node *new_node = malloc(sizeof(struct node));
        new_node->text = token;

        if (strcmp(token, "<") == 0) {
            // Start of tag
            new_node->next = root;
            root = new_node;
        } else if (strcmp(token, ">") == 0) {
            // End of tag
            if (root->next == NULL) {
                // No more tags, so this must be the end of the document
                break;
            }
            root = root->next;
        } else {
            // Normal text
            char *text = malloc(strlen(token) + 1);
            strcpy(text, token);
            new_node->text = text;
        }

        token = strtok(NULL, "<");
    }

    return root;
}

int main() {
    char *html = "<html><body>This is a test<p>This is a paragraph</p><ul><li>This is a list item</li></ul></body></html>";
    struct node *root = beautify(html);

    // Print the beautified HTML
    printf("Beautified HTML:\n");
    print_node(root);

    return 0;
}

void print_node(struct node *node) {
    if (node == NULL) {
        return;
    }

    printf(" %s", node->text);

    if (node->next != NULL) {
        print_node(node->next);
    }
}