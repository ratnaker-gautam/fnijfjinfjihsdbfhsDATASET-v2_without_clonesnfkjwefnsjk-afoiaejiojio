//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUF 1024
#define MAX_INDENT 20

void beautify_html(const char *input_file, const char *output_file);
void add_indentation(int level, FILE *out);
int is_tag_open(const char *str);
int is_tag_close(const char *str);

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

    char buffer[MAX_BUF];
    int indent_level = 0;  // To track the indentation level

    while (fgets(buffer, MAX_BUF, in) != NULL) {
        // Check for opening and closing tags
        if (is_tag_open(buffer)) {
            add_indentation(indent_level, out);
            fprintf(out, "%s", buffer);
            indent_level++;
        }
        else if (is_tag_close(buffer)) {
            indent_level--;
            add_indentation(indent_level, out);
            fprintf(out, "%s", buffer);
        }
        else {
            add_indentation(indent_level, out);
            fprintf(out, "%s", buffer);
        }
    }

    fclose(in);
    fclose(out);
}

void add_indentation(int level, FILE *out) {
    for (int i = 0; i < level; i++) {
        fprintf(out, "    ");  // Using 4 spaces for indent
    }
}

int is_tag_open(const char *str) {
    return (strstr(str, "<") && !strstr(str, "</")) ? 1 : 0;
}

int is_tag_close(const char *str) {
    return (strstr(str, "</") && strstr(str, ">")) ? 1 : 0;
}