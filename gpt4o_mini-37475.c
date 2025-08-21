//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENTATION_LEVEL 4
#define MAX_INDENTS 100

// Function to remove extra whitespace
void clean_whitespace(char *line) {
    char *src = line, *dst = line;
    int in_space = 0;
    
    while (*src) {
        if (*src == ' ' || *src == '\t') {
            if (!in_space) {
                *dst++ = ' '; 
                in_space = 1;
            }
        } else {
            *dst++ = *src;
            in_space = 0;
        }
        src++;
    }
    *dst = '\0'; // Null-terminate
}

// Function to indent the lines according to the styling
void indent_line(char *line, int indent_level) {
    for (int i = 0; i < indent_level * INDENTATION_LEVEL; i++) {
        printf(" ");
    }
    printf("%s\n", line);
}

// Function to beautify a HTML-like document
void beautify_html(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Behold! The document has vanished into thin air.\n");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int in_tag = 0;
    
    while (fgets(line, sizeof(line), file)) {
        clean_whitespace(line);

        if (strstr(line, "<html>")) {
            indent_level++;
        } else if (strstr(line, "</html>")) {
            indent_level--;
        } else if (strstr(line, "<body>")) {
            indent_level++;
        } else if (strstr(line, "</body>")) {
            indent_level--;
        } else if (strstr(line, "<br>") || strstr(line, "<hr>")) {
            indent_level += 0; // No need to change indent
        }

        // Determine if it is an opening or closing tag
        if (line[0] == '<' && line[1] != '/') {
            in_tag = 1; // We are within an opening tag
        } else if (line[0] == '<' && line[1] == '/') {
            in_tag = 0; // We are within a closing tag
        }

        // If we are in a tag, we need to indent accordingly
        if (!in_tag) {
            indent_level++;
        }

        // Indent the line
        indent_line(line, indent_level);
        
        // If we are still at the same level after processing, decrement
        if (in_tag) {
            indent_level--;
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Hark! Thou must provide the path to the scroll of HTML.\n");
        return EXIT_FAILURE;
    }

    beautify_html(argv[1]);

    fprintf(stdout, "Lo! The beautification of thine document is complete.\n");
    return EXIT_SUCCESS;
}