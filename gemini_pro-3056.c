//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NESTING_LEVEL 10

typedef struct {
    char *line;
    int length;
    int nesting_level;
} line_t;

typedef struct {
    int num_lines;
    line_t *lines;
} html_document_t;

html_document_t *html_document_new() {
    html_document_t *document = malloc(sizeof(html_document_t));
    if (document == NULL) {
        return NULL;
    }

    document->num_lines = 0;
    document->lines = NULL;

    return document;
}

void html_document_free(html_document_t *document) {
    if (document == NULL) {
        return;
    }

    for (int i = 0; i < document->num_lines; i++) {
        free(document->lines[i].line);
    }

    free(document->lines);
    free(document);
}

int html_document_add_line(html_document_t *document, char *line, int length) {
    if (document == NULL || line == NULL) {
        return -1;
    }

    line_t *new_line = malloc(sizeof(line_t));
    if (new_line == NULL) {
        return -1;
    }

    new_line->line = malloc(length + 1);
    if (new_line->line == NULL) {
        free(new_line);
        return -1;
    }

    memcpy(new_line->line, line, length);
    new_line->line[length] = '\0';
    new_line->length = length;
    new_line->nesting_level = 0;

    document->lines = realloc(document->lines, (document->num_lines + 1) * sizeof(line_t));
    if (document->lines == NULL) {
        free(new_line->line);
        free(new_line);
        return -1;
    }

    document->lines[document->num_lines] = *new_line;
    document->num_lines++;

    return 0;
}

int html_document_beautify(html_document_t *document) {
    if (document == NULL) {
        return -1;
    }

    for (int i = 0; i < document->num_lines; i++) {
        line_t *line = &document->lines[i];

        // Ignore empty lines
        if (line->length == 0) {
            continue;
        }

        // Determine the nesting level of the line
        int nesting_level = 0;
        for (int j = 0; j < line->length; j++) {
            if (line->line[j] == '<') {
                nesting_level++;
            } else if (line->line[j] == '>') {
                nesting_level--;
            }
        }

        // Update the nesting level of the line
        line->nesting_level = nesting_level;

        // Indent the line
        char *indentation = malloc((nesting_level + 1) * sizeof(char));
        if (indentation == NULL) {
            return -1;
        }

        for (int j = 0; j < nesting_level; j++) {
            indentation[j] = '\t';
        }

        indentation[nesting_level] = '\0';

        line->line = realloc(line->line, strlen(indentation) + line->length + 1);
        if (line->line == NULL) {
            free(indentation);
            return -1;
        }

        memmove(line->line + strlen(indentation), line->line, line->length + 1);
        memcpy(line->line, indentation, strlen(indentation));
        line->length += strlen(indentation);

        free(indentation);
    }

    return 0;
}

int main() {
    html_document_t *document = html_document_new();
    if (document == NULL) {
        return -1;
    }

    // Add some lines to the document
    html_document_add_line(document, "<html>", 6);
    html_document_add_line(document, "  <head>", 8);
    html_document_add_line(document, "    <title>My Page</title>", 24);
    html_document_add_line(document, "  </head>", 9);
    html_document_add_line(document, "  <body>", 8);
    html_document_add_line(document, "    <h1>Hello, world!</h1>", 24);
    html_document_add_line(document, "    <p>This is my first web page.</p>", 33);
    html_document_add_line(document, "  </body>", 9);
    html_document_add_line(document, "</html>", 7);

    // Beautify the document
    html_document_beautify(document);

    // Print the beautified document
    for (int i = 0; i < document->num_lines; i++) {
        printf("%s\n", document->lines[i].line);
    }

    html_document_free(document);

    return 0;
}