//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: distributed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>

#define MAX_DEPTH 4
#define INDENT_SIZE 4

struct node {
    char *text;
    int len;
    struct node *next;
};

struct node *parse_html(char *html) {
    struct node *root = NULL;
    char *token = strtok(html, "<");
    while (token != NULL) {
        if (strcmp(token, "<html") == 0) {
            root = (struct node *) malloc(sizeof(struct node));
            root->text = token;
            root->len = strcspn(token, ">");
            root->next = NULL;
            parse_html(token + 4); // skip <html> tag
        } else if (strcmp(token, "<head") == 0) {
            struct node *head = (struct node *) malloc(sizeof(struct node));
            head->text = token;
            head->len = strcspn(token, ">");
            head->next = root;
            root = head;
            parse_html(token + 4); // skip <head> tag
        } else if (strcmp(token, "<body") == 0) {
            struct node *body = (struct node *) malloc(sizeof(struct node));
            body->text = token;
            body->len = strcspn(token, ">");
            body->next = root;
            root = body;
            parse_html(token + 4); // skip <body> tag
        } else {
            struct node *node = (struct node *) malloc(sizeof(struct node));
            node->text = token;
            node->len = strcspn(token, ">");
            node->next = NULL;
            if (root->next == NULL) {
                root->next = node;
            } else {
                root->next->next = node;
            }
        }
        token = strtok(NULL, "<");
    }
    return root;
}

void format_html(struct node *root) {
    char *buffer = NULL;
    size_t buffer_size = 0;
    struct node *current = root;
    while (current != NULL) {
        if (current->next != NULL) {
            size_t len = strlen(current->text) + INDENT_SIZE;
            if (buffer_size < len) {
                buffer_size = len;
                buffer = realloc(buffer, buffer_size);
            }
            snprintf(buffer, buffer_size, "%s%s", current->text, current->next->text);
            current = current->next;
        } else {
            size_t len = strlen(current->text);
            if (buffer_size < len) {
                buffer_size = len;
                buffer = realloc(buffer, buffer_size);
            }
            strcpy(buffer, current->text);
            current = NULL;
        }
    }
    printf("%s\n", buffer);
    free(buffer);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }
    char *input_file = argv[1];
    char *html = NULL;
    struct node *root = NULL;

    // read input file
    FILE *file = fopen(input_file, "r");
    if (file == NULL) {
        perror("Failed to open input file");
        return 2;
    }
    char buffer[4096];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        html = buffer;
    }
    fclose(file);

    // parse HTML
    root = parse_html(html);

    // format HTML
    format_html(root);

    return 0;
}