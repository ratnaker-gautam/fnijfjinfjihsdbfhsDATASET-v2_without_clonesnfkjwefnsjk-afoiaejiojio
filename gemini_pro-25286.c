//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NESTING_DEPTH 10

struct tag_stack {
    char *tags[MAX_NESTING_DEPTH];
    int top;
};

typedef struct tag_stack tag_stack;

tag_stack stack;

void push_tag(char *tag) {
    if (stack.top < MAX_NESTING_DEPTH) {
        stack.tags[stack.top++] = tag;
    } else {
        fprintf(stderr, "Error: Nesting depth exceeded.\n");
        exit(EXIT_FAILURE);
    }
}

char *pop_tag() {
    if (stack.top > 0) {
        return stack.tags[--stack.top];
    } else {
        fprintf(stderr, "Error: No more tags to pop.\n");
        exit(EXIT_FAILURE);
    }
}

int is_tag_open(char *tag) {
    for (int i = 0; i < stack.top; i++) {
        if (strcmp(stack.tags[i], tag) == 0) {
            return 1;
        }
    }
    return 0;
}

void print_indentation(int level) {
    for (int i = 0; i < level; i++) {
        printf("    ");
    }
}

void beautify_html(char *html) {
    char *line, *p, *q;
    int level = 0;

    line = strtok(html, "\n");
    while (line != NULL) {
        p = line;
        while (*p != '\0') {
            if (*p == '<') {
                q = p + 1;
                while (*q != '>' && *q != '\0') {
                    q++;
                }
                if (*q == '>') {
                    *q = '\0';
                    if (strncmp(p + 1, "!--", 3) == 0) {
                        printf("%s\n", line);
                    } else if (strncmp(p + 1, "/html", 5) == 0) {
                        level--;
                        print_indentation(level);
                        printf("%s\n", line);
                    } else if (is_tag_open(p + 1)) {
                        printf("%s\n", line);
                    } else {
                        print_indentation(level);
                        printf("%s\n", line);
                        push_tag(p + 1);
                        level++;
                    }
                    p = q + 1;
                } else {
                    printf("%s\n", line);
                    p = q;
                }
            } else {
                p++;
            }
        }
        line = strtok(NULL, "\n");
    }

    while (stack.top > 0) {
        printf("%s\n", pop_tag());
        level--;
    }
}

int main() {
    char html[] = "<html>\n"
                   "  <head>\n"
                   "    <title>My Website</title>\n"
                   "  </head>\n"
                   "  <body>\n"
                   "    <h1>Welcome to My Website</h1>\n"
                   "    <p>This is my website. It is still under construction, but I hope you enjoy it so far.</p>\n"
                   "    <ul>\n"
                   "      <li>Item 1</li>\n"
                   "      <li>Item 2</li>\n"
                   "      <li>Item 3</li>\n"
                   "    </ul>\n"
                   "  </body>\n"
                   "</html>";

    beautify_html(html);

    return 0;
}