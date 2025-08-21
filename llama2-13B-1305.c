//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 100
#define MAX_INDENT 4

struct node {
    char *text;
    struct node *next;
};

struct node *parse_html(const char *html) {
    struct node *root = NULL;
    char *token = NULL;

    while ((token = strtok(html, "<")) != NULL) {
        if (strcmp(token, "<html") == 0) {
            root = malloc(sizeof(struct node));
            root->text = strdup("<html");
            root->next = NULL;
        } else if (strcmp(token, "<head") == 0) {
            struct node *head = malloc(sizeof(struct node));
            head->text = strdup("<head");
            head->next = root;
            root = head;
        } else if (strcmp(token, "<body") == 0) {
            struct node *body = malloc(sizeof(struct node));
            body->text = strdup("<body");
            body->next = root;
            root = body;
        } else if (strcmp(token, "</html") == 0) {
            break;
        } else {
            struct node *node = malloc(sizeof(struct node));
            node->text = strdup(token);
            node->next = root;
            root = node;
        }
    }

    return root;
}

void print_html(struct node *root) {
    char *buffer = malloc(MAX_LINE_LENGTH);
    char *cursor = buffer;

    while (root != NULL) {
        if (cursor - buffer > MAX_LINE_LENGTH - 1) {
            break;
        }

        if (root->next == NULL) {
            *cursor++ = '>';
            *cursor++ = '>';
            *cursor++ = '>';
            *cursor++ = '/';
            *cursor++ = '>';
            *cursor++ = '>';
            *cursor++ = '<';
            *cursor++ = '/';
            *cursor++ = '>';
        } else {
            *cursor++ = '<';
            *cursor++ = ' ';
            *cursor++ = root->text[0];
            *cursor++ = root->text[1];
            *cursor++ = '>';
            *cursor++ = '>';
            *cursor++ = '>';
        }

        root = root->next;
    }

    printf("%s\n", buffer);
    free(buffer);
}

int main() {
    const char *html = "<html><head><title>My Beautiful HTML</title></head><body>This is a <b>beautiful</b> page.</body></html>";
    struct node *root = parse_html(html);
    print_html(root);
    return 0;
}