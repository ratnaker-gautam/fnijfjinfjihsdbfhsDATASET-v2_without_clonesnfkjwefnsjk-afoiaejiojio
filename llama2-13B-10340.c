//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAB_WIDTH 4

struct Node {
    char *text;
    struct Node *next;
};

struct Node *beautify(char *html) {
    struct Node *root = NULL;
    char *token;
    char *text;

    // Tokenize the HTML into individual elements
    while ((token = strtok(html, "<")) != NULL) {
        if (*token == '!' || *token == '?' || *token == '&') {
            // Ignore invalid HTML characters
            continue;
        }

        // Parse the element name and attributes
        text = token;
        while ((token = strtok(NULL, ">")) != NULL) {
            if (*token == '/') {
                // Closing tag, pop the current node
                if (root->next != NULL) {
                    root = root->next;
                }
            } else if (*token == '>') {
                // Opening tag, create a new node
                struct Node *node = (struct Node *)calloc(1, sizeof(struct Node));
                node->text = text;
                node->next = root;
                root = node;
                text = NULL;
            }
        }
    }

    // Remove any remaining whitespace
    root->next = NULL;
    while (root->next != NULL) {
        struct Node *temp = root->next;
        root->next = temp->next;
        free(temp);
    }

    return root;
}

int main() {
    char html[] = "<html><body><p>Hello, world!</p><i>This is a <b>beautified</b> HTML document.</i></body></html>";
    struct Node *node = beautify(html);

    // Print the beautified HTML
    printf("%s\n", node->text);

    return 0;
}