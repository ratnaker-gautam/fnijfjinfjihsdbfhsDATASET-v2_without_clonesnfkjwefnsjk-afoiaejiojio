//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_LINE_LEN 1024
#define MAX_DEPTH 5

struct node {
    char *line;
    struct node *next;
};

struct node *parse_text(char *text) {
    struct node *root = NULL;
    char *line = text;

    while (*line != '\0') {
        if (*line == '\n') {
            if (root == NULL) {
                root = malloc(sizeof(struct node));
                root->line = line;
                root->next = NULL;
                return root;
            } else {
                struct node *new_node = malloc(sizeof(struct node));
                new_node->line = line;
                new_node->next = root;
                root = new_node;
            }
            line++;
            continue;
        }

        if (*line == ' ') {
            while (*line == ' ') {
                line++;
            }
            continue;
        }

        if (*line == '{') {
            int depth = 1;
            while (*line != '}') {
                if (*line == '}') {
                    depth--;
                } else if (*line == '{') {
                    depth++;
                }
                line++;
            }
            if (depth == 0) {
                struct node *new_node = malloc(sizeof(struct node));
                new_node->line = line;
                new_node->next = root;
                root = new_node;
            }
        }
    }

    return root;
}

int main() {
    char text[] = "Hello world! \nThis is a test. { ABC } DEF };";
    struct node *root = parse_text(text);

    while (root != NULL) {
        printf("%s\n", root->line);
        root = root->next;
    }

    return 0;
}