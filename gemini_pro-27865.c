//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *data;
    struct node *next;
} node;

node *create_node(char *data) {
    node *new_node = (node *) malloc(sizeof(node));
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

void beautify_html(char *html, node **head) {
    char *token = strtok(html, "<>");
    while (token != NULL) {
        if (token[0] == '<') {
            node *new_node = create_node(token);
            if (*head == NULL) {
                *head = new_node;
            } else {
                new_node->next = *head;
                *head = new_node;
            }
            beautify_html(token + 1, head);
        } else {
            node *new_node = create_node(token);
            new_node->next = *head;
            *head = new_node;
        }
        token = strtok(NULL, "<>");
    }
}

void print_beautified_html(node *head) {
    node *current = head;
    while (current != NULL) {
        printf("%s\n", current->data);
        current = current->next;
    }
}

int main() {
    char *html = "<html><head><title>My Website</title></head><body><h1>Welcome to my website!</h1></body></html>";
    node *head = NULL;
    beautify_html(html, &head);
    print_beautified_html(head);
    return 0;
}