//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define INITIAL_BUFFER_SIZE 1024
#define INDENTATION_SIZE 4

typedef struct {
    char *buffer;
    size_t size;
    size_t capacity;
} StringBuffer;

void initStringBuffer(StringBuffer *sb) {
    sb->capacity = INITIAL_BUFFER_SIZE;
    sb->size = 0;
    sb->buffer = malloc(sb->capacity * sizeof(char));
    if (!sb->buffer) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
}

void appendToBuffer(StringBuffer *sb, const char *str) {
    size_t len = strlen(str);
    while (sb->size + len >= sb->capacity) {
        sb->capacity *= 2;
        sb->buffer = realloc(sb->buffer, sb->capacity);
        if (!sb->buffer) {
            fprintf(stderr, "Memory reallocation failed!\n");
            exit(EXIT_FAILURE);
        }
    }
    strcpy(sb->buffer + sb->size, str);
    sb->size += len;
}

void freeStringBuffer(StringBuffer *sb) {
    free(sb->buffer);
}

bool isWhitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n';
}

void indentLine(StringBuffer *sb, int level) {
    for (int i = 0; i < level * INDENTATION_SIZE; i++) {
        appendToBuffer(sb, " ");
    }
}

void beautifyHTML(const char *html, StringBuffer *result) {
    bool insideTag = false;
    bool insideQuote = false;
    int indentLevel = 0;

    for (const char *p = html; *p; p++) {
        if (*p == '<') {
            if (!insideQuote) {
                if (*(p + 1) == '/') {
                    indentLevel--;
                }
                indentLine(result, indentLevel);
                insideTag = true;
            }
        } else if (*p == '>') {
            insideTag = false;
            indentLine(result, indentLevel);
            if (*(p - 1) != '/') {
                if (*(p - 1) != ' ') {
                    indentLevel++;
                }
            }
            appendToBuffer(result, ">\n");
            continue;
        } else if (*p == '"' || *p == '\'') {
            insideQuote = !insideQuote;
        }

        if (insideTag && isWhitespace(*p)) {
            continue;
        }

        appendToBuffer(result, (char[]){*p, '\0'});
    }
}

int main() {
    const char *testHTML = "<html><head><title>Test Document</title></head>"
                           "<body><h1>Main Heading</h1>"
                           "<p>This is a sample paragraph with <a href=\"http://example.com\">a link</a>.</p>"
                           "</body></html>";

    StringBuffer result;
    initStringBuffer(&result);

    beautifyHTML(testHTML, &result);

    printf("%s", result.buffer);

    freeStringBuffer(&result);

    return 0;
}