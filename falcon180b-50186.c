//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_TAG_LENGTH 100

typedef struct {
    char *tag;
    char *attributes;
    char *content;
} HTMLTag;

HTMLTag* parseTag(char *line) {
    HTMLTag *tag = malloc(sizeof(HTMLTag));
    tag->tag = strtok(line, " ");
    tag->attributes = strtok(NULL, " ");
    tag->content = strtok(NULL, ">");
    return tag;
}

void printTag(HTMLTag *tag) {
    printf("<%s %s>%s", tag->tag, tag->attributes, tag->content);
}

void indent(int level) {
    for (int i = 0; i < level; i++) {
        printf("    ");
    }
}

void formatHTML(char *html) {
    int level = 0;
    HTMLTag *tag = NULL;
    char *line = strtok(html, "\n");

    while (line!= NULL) {
        if (strlen(line) > MAX_LINE_LENGTH) {
            printf("Error: Line too long\n");
            exit(1);
        }

        if (line[0] == '<') {
            tag = parseTag(line);
            if (tag->tag[0] == '/') {
                level--;
            } else {
                level++;
            }
        } else {
            if (level > 0) {
                indent(level);
                printf("%s", line);
            }
        }

        line = strtok(NULL, "\n");
    }

    if (level > 0) {
        printf("\n");
    }
}

int main() {
    char *html = "<!DOCTYPE html>\n"
                  "<html>\n"
                  "  <head>\n"
                  "    <title>Example</title>\n"
                  "  </head>\n"
                  "  <body>\n"
                  "    <h1>Hello, world!</h1>\n"
                  "    <p>This is an example of HTML formatting.</p>\n"
                  "  </body>\n"
                  "</html>";

    formatHTML(html);

    return 0;
}