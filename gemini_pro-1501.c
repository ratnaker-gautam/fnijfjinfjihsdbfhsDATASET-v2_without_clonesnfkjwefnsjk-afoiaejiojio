//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024

struct tag_info {
    char *tag;
    int open;
};

struct tag_stack {
    struct tag_info *tags;
    int count;
};

void push_tag(struct tag_stack *stack, char *tag) {
    stack->tags = realloc(stack->tags, sizeof(struct tag_info) * (stack->count + 1));
    stack->tags[stack->count].tag = strdup(tag);
    stack->tags[stack->count].open = 1;
    stack->count++;
}

void pop_tag(struct tag_stack *stack) {
    if (stack->count > 0) {
        free(stack->tags[stack->count - 1].tag);
        stack->count--;
    }
}

char *beautify(char *html) {
    struct tag_stack stack;
    stack.count = 0;
    stack.tags = NULL;

    char *result = malloc(strlen(html) * 2);
    int result_length = 0;

    char *line = strtok(html, "\n");
    while (line) {
        int line_length = strlen(line);
        for (int i = 0; i < line_length; i++) {
            if (line[i] == '<') {
                if (i + 1 < line_length && line[i + 1] == '/') {
                    pop_tag(&stack);
                    result[result_length++] = line[i];
                    result[result_length++] = line[i + 1];
                    i++;
                } else {
                    char *tag = malloc(MAX_LINE_LENGTH);
                    int tag_length = 0;
                    i++;
                    while (i < line_length && line[i] != '>') {
                        tag[tag_length++] = line[i];
                        i++;
                    }
                    tag[tag_length] = '\0';
                    push_tag(&stack, tag);
                    result[result_length++] = '<';
                    result[result_length++] = '/';
                    result[result_length++] = tag[0];
                    result[result_length++] = '>';
                    free(tag);
                }
            } else {
                result[result_length++] = line[i];
            }
        }
        result[result_length++] = '\n';
        line = strtok(NULL, "\n");
    }

    return result;
}

int main() {
    char *html = "<html><head><title>Hello, world!</title></head><body><h1>Hello, world!</h1></body></html>";
    char *beautified_html = beautify(html);
    printf("%s", beautified_html);
    free(beautified_html);

    return 0;
}