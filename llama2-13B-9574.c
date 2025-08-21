//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LEN 1024
#define MAX_INDENT 4

struct node {
    char *text;
    int len;
    struct node *next;
};

struct node *beautify(char *html) {
    struct node *root = NULL;
    char *ptr = html;
    int indent = 0;

    while (*ptr != '\0') {
        if (*ptr == '<') {
            char *tag = ptr + 1;
            int tag_len = strcspn(tag, ">");
            char *text = strtok(tag + 1, " ");

            struct node *node = malloc(sizeof(struct node));
            node->text = text;
            node->len = tag_len;
            node->next = root;
            root = node;

            while (*ptr != '>') {
                if (*ptr == ' ') {
                    indent++;
                } else if (*ptr == '>') {
                    break;
                }
                ptr++;
            }

            if (indent > MAX_INDENT) {
                node->next = realloc(node, sizeof(struct node) * (indent + 1));
                node = node->next;
                indent = 0;
            }

            while (*ptr == ' ') {
                ptr++;
                indent++;
            }
        } else {
            ptr++;
        }
    }

    return root;
}

int main() {
    char html[] = "<html><body>Hello world!</body></html>";
    struct node *root = beautify(html);

    char *buf = malloc(sizeof(char) * strlen(html));
    char *ptr = buf;
    struct node *current = root;

    while (current != NULL) {
        int len = current->len;
        memcpy(ptr, current->text, len);
        ptr += len;
        current = current->next;
    }

    printf("%s\n", buf);

    return 0;
}