//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAB_SIZE 4

struct node {
    char *text;
    struct node *next;
};

struct node *parse_html(const char *html) {
    struct node *root = NULL;
    char *token = NULL;
    char *text = NULL;

    while (html && (token = strtok(html, "<")) != NULL) {
        if (strcmp(token, "<html") == 0) {
            root = malloc(sizeof(struct node));
            root->text = strdup(token);
            root->next = NULL;
        } else if (strcmp(token, "<head") == 0) {
            struct node *head = malloc(sizeof(struct node));
            head->text = strdup(token);
            head->next = root;
            root = head;
        } else if (strcmp(token, "<body") == 0) {
            struct node *body = malloc(sizeof(struct node));
            body->text = strdup(token);
            body->next = root;
            root = body;
        } else if (strcmp(token, "<p") == 0) {
            struct node *p = malloc(sizeof(struct node));
            p->text = strdup(token);
            p->next = root;
            root = p;
        } else if (strcmp(token, "<br") == 0) {
            struct node *br = malloc(sizeof(struct node));
            br->text = strdup(token);
            br->next = root;
            root = br;
        } else if (strcmp(token, "</body") == 0) {
            struct node *body_end = malloc(sizeof(struct node));
            body_end->text = strdup(token);
            body_end->next = root;
            root = body_end;
        } else if (strcmp(token, "</html") == 0) {
            struct node *html_end = malloc(sizeof(struct node));
            html_end->text = strdup(token);
            html_end->next = root;
            root = html_end;
        }
    }

    return root;
}

void print_html(struct node *html) {
    while (html != NULL) {
        printf("%s", html->text);
        html = html->next;
    }
}

int main() {
    const char *html = "<html><head><title>Beautified HTML</title></head><body><p>This is a sample <b>beautified</b> HTML document.</p><br><p>Note the use of <i>italic</i> text.</p></body></html>";
    struct node *root = parse_html(html);
    print_html(root);
    return 0;
}