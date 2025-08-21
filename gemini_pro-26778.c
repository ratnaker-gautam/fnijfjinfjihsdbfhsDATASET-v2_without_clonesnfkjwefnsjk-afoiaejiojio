//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *data;
    int length;
} line_t;

typedef struct {
    line_t *lines;
    int num_lines;
} html_t;

html_t *html_new() {
    html_t *html = malloc(sizeof(html_t));
    html->lines = NULL;
    html->num_lines = 0;
    return html;
}

void html_free(html_t *html) {
    for (int i = 0; i < html->num_lines; i++) {
        free(html->lines[i].data);
    }
    free(html->lines);
    free(html);
}

int html_load_file(html_t *html, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, f) != NULL) {
        html_add_line(html, line);
    }

    fclose(f);
    return 0;
}

void html_add_line(html_t *html, const char *line) {
    line_t *new_line = malloc(sizeof(line_t));
    new_line->data = malloc(strlen(line) + 1);
    strcpy(new_line->data, line);
    new_line->length = strlen(line);
    html->lines = realloc(html->lines, (html->num_lines + 1) * sizeof(line_t));
    html->lines[html->num_lines] = *new_line;
    html->num_lines++;
}

void html_beautify(html_t *html) {
    for (int i = 0; i < html->num_lines; i++) {
        line_t *line = &html->lines[i];

        // Remove leading whitespace.
        while (line->length > 0 && isspace(line->data[0])) {
            line->data++;
            line->length--;
        }

        // Remove trailing whitespace.
        while (line->length > 0 && isspace(line->data[line->length - 1])) {
            line->data[line->length - 1] = '\0';
            line->length--;
        }

        // Indent the line by 2 spaces.
        for (int j = 0; j < 2; j++) {
            line->data = realloc(line->data, line->length + 1);
            memmove(line->data + 2, line->data, line->length);
            line->data[0] = ' ';
            line->data[1] = ' ';
            line->length += 2;
        }
    }
}

void html_print(html_t *html) {
    for (int i = 0; i < html->num_lines; i++) {
        printf("%s", html->lines[i].data);
    }
}

int main() {
    html_t *html = html_new();
    html_load_file(html, "input.html");
    html_beautify(html);
    html_print(html);
    html_free(html);
    return 0;
}