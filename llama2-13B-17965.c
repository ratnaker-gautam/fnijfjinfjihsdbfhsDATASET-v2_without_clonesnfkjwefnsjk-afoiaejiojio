//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 4
#define SPACE_STR "\t "

struct node {
    char *text;
    struct node *next;
};

struct html_element {
    char *name;
    struct node *children;
    struct html_element *next;
};

void free_node(struct node *node) {
    if (node == NULL) return;
    free(node->text);
    free_node(node->next);
    free(node);
}

void free_html_element(struct html_element *element) {
    if (element == NULL) return;
    free(element->name);
    free_node(element->children);
    free_html_element(element->next);
    free(element);
}

void html_beautify(char *input) {
    struct html_element *root = NULL;
    struct node *current = NULL;
    struct node *previous = NULL;
    char *line = NULL;
    char *token = NULL;
    int line_number = 0;

    // Parse input HTML
    char *ptr = input;
    while (*ptr != '\0') {
        if (*ptr == '<') {
            // Start of tag
            token = ptr;
            while (*ptr != '>') {
                if (*ptr == ' ') {
                    // Eat whitespace
                    ptr++;
                } else {
                    // Eat tag name
                    token = ptr;
                }
            }
            // Eat '>'
            ptr++;

            // Create new HTML element
            struct html_element *new_element = (struct html_element *)malloc(sizeof(struct html_element));
            new_element->name = token;
            new_element->children = current;
            current = NULL;
            previous = NULL;

            // Add to root
            root = new_element;
        } else if (*ptr == '>') {
            // End of tag
            if (current != NULL) {
                // Add current node to parent
                current->next = previous;
                previous = current;
                current = NULL;
            }
        } else {
            // Add text to current node
            if (current != NULL) {
                if (previous == NULL) {
                    current->text = line;
                } else {
                    previous->next = (struct node *)malloc(sizeof(struct node));
                    previous = previous->next;
                    previous->text = line;
                }
            }
        }

        // Get next character
        ptr++;
        line = NULL;
    }

    // Beautify HTML
    struct html_element *current_element = root;
    while (current_element != NULL) {
        // Indent current element
        int indent = current_element->name == NULL ? 0 : strcspn(current_element->name, " ");
        for (int i = 0; i < indent; i++) {
            current_element->name = (char *)realloc(current_element->name, strlen(current_element->name) + 1);
            strcat(current_element->name, SPACE_STR);
        }

        // Beautify children
        struct html_element *next_element = current_element->next;
        while (next_element != NULL) {
            html_beautify(next_element->name);
            next_element = next_element->next;
        }

        // Free current element
        free_html_element(current_element);

        // Move to next element
        current_element = current_element->next;
    }

    // Free remaining nodes
    while (current != NULL) {
        free_node(current);
        current = previous;
    }
}

int main() {
    char input[] = "<html><body>Hello <i>world</i>!</body></html>";
    html_beautify(input);
    return 0;
}