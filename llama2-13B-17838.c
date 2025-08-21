//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAB_WIDTH 4

struct Node {
    char *text;
    struct Node *next;
};

struct Node *parse_html(char *html) {
    struct Node *root = NULL;
    char *token = strtok(html, "<");
    while (token != NULL) {
        if (strncmp(token, "<tag", 4) == 0) {
            struct Node *node = malloc(sizeof(struct Node));
            node->text = token + 4;
            node->next = root;
            root = node;
        } else if (strncmp(token, "</tag>", 6) == 0) {
            struct Node *current = root;
            while (current->next != NULL && strcmp(current->next->text, token + 6) != 0) {
                current = current->next;
            }
            current->next = current->next->next;
            free(current->next);
        } else {
            printf("Unexpected token: %s\n", token);
        }
        token = strtok(NULL, "<");
    }
    return root;
}

void beautify_html(char *html) {
    struct Node *root = parse_html(html);
    char *out = NULL;
    struct Node *current = root;
    while (current != NULL) {
        char *text = current->text;
        if (strncmp(text, "<", 1) == 0) {
            out = malloc(strlen(out) + strlen(text) + 1);
            strcat(out, text);
            current = current->next;
        } else {
            out = malloc(strlen(out) + strlen(text) + 1);
            strcat(out, text);
            while (current->next != NULL && strcmp(current->next->text, text) != 0) {
                current = current->next;
            }
            current->next = current->next->next;
            free(current->next);
        }
    }
    printf("%s\n", out);
    free(out);
}

int main() {
    char html[] = "<html><body><p>This is a test</p><ul><li>Item 1</li><li>Item 2</li></ul></body></html>";
    beautify_html(html);
    return 0;
}