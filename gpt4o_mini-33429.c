//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 4
#define TAB "    "
#define NEWLINE "\n"

void beautify_html(const char *input_file, const char *output_file);
void indent_line(const char *line, FILE *out);
int is_opening_tag(const char *line);
int is_closing_tag(const char *line);
int count_open_tags(const char *line);
int count_close_tags(const char *line);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file.html> <output_file.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautify_html(argv[1], argv[2]);

    return EXIT_SUCCESS;
}

void beautify_html(const char *input_file, const char *output_file) {
    FILE *in = fopen(input_file, "r");
    if (in == NULL) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    FILE *out = fopen(output_file, "w");
    if (out == NULL) {
        perror("Error opening output file");
        fclose(in);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;

    while (fgets(line, sizeof(line), in) != NULL) {
        indent_line(line, out);
        
        if (is_opening_tag(line)) {
            indent_level++;
        } else if (is_closing_tag(line)) {
            indent_level--;
        }
    }

    fclose(in);
    fclose(out);
}

void indent_line(const char *line, FILE *out) {
    static int indent_level = 0; // Keep track of the current indent level
    int open_tags = count_open_tags(line);
    int close_tags = count_close_tags(line);

    indent_level += open_tags; // Increase indent for opening tags
    for (int i = 0; i < indent_level; i++) {
        fputs(TAB, out); // Print indentation
    }
    fputs(line, out); // Print the line

    indent_level -= close_tags; // Decrease indent for closing tags
}

int is_opening_tag(const char *line) {
    return (strstr(line, "<") != NULL && strstr(line, "/") == NULL);
}

int is_closing_tag(const char *line) {
    return (strstr(line, "</") != NULL);
}

int count_open_tags(const char *line) {
    int count = 0;
    const char *p = line;
    while ((p = strstr(p, "<")) != NULL) {
        if (*(p + 1) != '/') {
            count++;
        }
        p++;
    }
    return count;
}

int count_close_tags(const char *line) {
    int count = 0;
    const char *p = line;
    while ((p = strstr(p, "</")) != NULL) {
        count++;
        p += 2; // Move past the closing tag
    }
    return count;
}