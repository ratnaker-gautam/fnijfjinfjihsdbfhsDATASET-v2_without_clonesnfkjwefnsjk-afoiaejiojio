//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 4

struct Node {
    char *text;
    struct Node *next;
};

struct Node *beautify(char *html) {
    struct Node *root = NULL;
    char *token = NULL;
    char *text = NULL;
    int indent = 0;

    // Tokenize the HTML into individual elements
    while (html != NULL && (token = strtok(html, "<")) != NULL) {
        // Check if the token is a start tag
        if (strncmp(token, "<", 1) == 0) {
            // Start a new node for the element
            struct Node *node = malloc(sizeof(struct Node));
            node->text = token + 1; // Skip the <
            node->next = root;
            root = node;
        } else {
            // Add the text to the current node
            if (text == NULL) {
                text = token;
            } else {
                text = malloc(sizeof(char) * (strlen(text) + strlen(token) + 1));
                strcat(text, token);
            }
        }
        html = NULL;
    }

    // Indent the text for each element
    for (struct Node *node = root; node != NULL; node = node->next) {
        int i = 0;
        for (char *c = node->text; *c != '\0'; c++) {
            if (*c == '\n') {
                indent++;
            } else if (*c == '\r') {
                indent++;
            } else if (*c == '<') {
                break;
            }
            i++;
        }
        node->text = malloc(sizeof(char) * (i + 1));
        strcpy(node->text, node->text);
        for (int j = 0; j < indent; j++) {
            node->text[j] = ' ';
        }
    }

    return root;
}

int main() {
    char html[] = "<html><body>Hello <i>world</i>!</body></html>";
    struct Node *node = beautify(html);
    printf("Beautified HTML:\n");
    for (struct Node *current = node; current != NULL; current = current->next) {
        printf("%s\n", current->text);
    }
    return 0;
}