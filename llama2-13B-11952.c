//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 200
#define MAX_INDENT 4

struct node {
    char *text;
    struct node *next;
};

struct node *parse_html(const char *html) {
    struct node *root = NULL;
    char *line = NULL;
    char *token = NULL;

    while ((line = strtok(html, "<")) != NULL) {
        token = strtok(line, ">");
        if (token != NULL) {
            struct node *node = malloc(sizeof(struct node));
            node->text = token;
            node->next = root;
            root = node;
        }
    }

    return root;
}

void pretty_print(struct node *node) {
    char *line = NULL;
    char *token = NULL;
    int indent = 0;

    while (node != NULL) {
        if (node->text[0] == '<') {
            line = node->text;
            token = strtok(line, ">");
            if (token != NULL) {
                pretty_print(parse_html(token));
            }
        } else {
            if (indent > MAX_INDENT) {
                line = malloc(sizeof(char) * (strlen(node->text) + 1));
                strcpy(line, node->text);
                indent = 0;
            }
            line[indent] = ' ';
            indent++;
            printf("%s%s", line, node->text);
        }
        node = node->next;
    }
}

int main() {
    char html[] = "<html><body>This is a <b>beautiful</b> paragraph.</body></html>";
    struct node *root = parse_html(html);
    pretty_print(root);
    return 0;
}