//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 4

struct node {
    char *text;
    struct node *next;
};

struct node *parse_html(char *html) {
    struct node *root = NULL;
    char *token = NULL;
    char *text = NULL;

    while (html && (token = strtok(html, "<")) != NULL) {
        if (strcmp(token, "<html") == 0) {
            root = malloc(sizeof(struct node));
            root->text = strdup(token);
        } else if (strcmp(token, "<head") == 0) {
            root->next = malloc(sizeof(struct node));
            root->next->text = strdup(token);
        } else if (strcmp(token, "<body") == 0) {
            root->next = malloc(sizeof(struct node));
            root->next->text = strdup(token);
        } else if (strcmp(token, "<p") == 0) {
            struct node *node = malloc(sizeof(struct node));
            node->text = strdup(token);
            node->next = root;
            root = node;
        } else if (strcmp(token, "</p") == 0) {
            root = root->next;
        } else if (strcmp(token, "</body") == 0) {
            root = root->next;
        } else if (strcmp(token, "</html") == 0) {
            root = NULL;
        }
        html = NULL;
    }

    return root;
}

void print_html(struct node *root) {
    char *text = NULL;
    struct node *current = root;

    while (current != NULL) {
        text = current->text;
        if (strcmp(text, "<p") == 0) {
            printf("%s", text);
            current = current->next;
        } else {
            printf("%s\n", text);
            current = current->next;
        }
    }
}

int main() {
    char html[] = "<html><head><title>Beautiful HTML</title></head><body><p>This is a <b>beautiful</b> HTML document.</p><p>With<i>emphasis</i> and <u>underlined</u> text.</p></body></html>";
    struct node *root = parse_html(html);
    print_html(root);
    return 0;
}