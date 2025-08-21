//MISTRAL-7B DATASET v1.0 Category: HTML beautifier ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void indent(int level) {
    for (int i = 0; i < level; i++)
        printf("%s", "\t");
}

void print_tag(const char *tag, int is_open, int level) {
    if (is_open) {
        printf("<%s", tag);
        if (strcmp(tag, "html") == 0 || strcmp(tag, "head") == 0 || strcmp(tag, "body") == 0) {
            indent(level + 1);
            printf(">\n");
        } else {
            printf(">\n");
            indent(level + 1);
        }
    } else {
        if (strcmp(tag, "/html") == 0 || strcmp(tag, "/head") == 0 || strcmp(tag, "/body") == 0) {
            indent(level);
            printf("</%s>\n", tag);
            indent(level);
            printf("%s", "</body>");
            indent(level);
            printf("%s", "</html>");
        } else {
            printf("%s</%s>\n", "", tag);
        }
    }
}

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token = NULL;
    int level = 0;
    int is_tag = 0;

    if (argc != 2) {
        printf("Usage: %s <html_file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        token = strtok(line, " \t\n\r<");
        if (token != NULL) {
            if (is_tag && strstr(token, "/>") != NULL) {
                is_tag = 0;
                print_tag(token, 0, level);
            } else if (strstr(token, "<") != NULL) {
                is_tag = 1;
                print_tag(token, 1, level);
            } else {
                indent(level);
                printf("%s", token);
            }
        }
    }

    fclose(file);

    return 0;
}