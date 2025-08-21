//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 4

struct node {
    char *text;
    struct node *next;
};

struct node *beautify(char *html) {
    struct node *root = NULL;
    char *text = html;
    char *next = NULL;

    while (*text != '\0') {
        if (*text == '<') {
            next = strchr(text, '>');
            if (next != NULL) {
                char *tag = text;
                text = next + 1;

                // Check if the tag is self-closing
                if (next[1] == '/') {
                    struct node *node = malloc(sizeof(struct node));
                    node->text = tag;
                    node->next = root;
                    root = node;
                } else {
                    struct node *node = malloc(sizeof(struct node));
                    node->text = tag;
                    node->next = NULL;
                    root = node;

                    // Recursively beautify the tag's contents
                    node->next = beautify(text);
                }
            }
        } else {
            // Append the current character to the current node's text
            if (root != NULL) {
                root->text = realloc(root->text, strlen(root->text) + 1 + (int)(next - text));
                strcat(root->text, text);
            }
        }

        text = next;
    }

    return root;
}

int main() {
    char html[] = "<html><body><p>This is a paragraph of text<br>with a <b>bold</b> word</p><ul><li>Item 1</li><li>Item 2</li></ul></body></html>";
    struct node *root = beautify(html);

    // Print the beautified HTML
    printf("%s\n", root->text);

    return 0;
}