//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 256

typedef enum { false, true } bool;

void beautify_html(const char *input_file, const char *output_file);
void indent_line(char *line, int indent_level);
bool is_opening_tag(const char *line);
bool is_closing_tag(const char *line);
int count_opening_tags(const char *line);
int count_closing_tags(const char *line);
void process_lines(FILE *input_file, FILE *output_file);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.html> <output.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautify_html(argv[1], argv[2]);
    return EXIT_SUCCESS;
}

void beautify_html(const char *input_file, const char *output_file) {
    FILE *in_file = fopen(input_file, "r");
    if (in_file == NULL) {
        perror("Failed to open input file");
        exit(EXIT_FAILURE);
    }

    FILE *out_file = fopen(output_file, "w");
    if (out_file == NULL) {
        perror("Failed to open output file");
        fclose(in_file);
        exit(EXIT_FAILURE);
    }

    process_lines(in_file, out_file);

    fclose(in_file);
    fclose(out_file);
}

void process_lines(FILE *input_file, FILE *output_file) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;

    while (fgets(line, sizeof(line), input_file) != NULL) {
        char tmp_line[MAX_LINE_LENGTH];
        strcpy(tmp_line, line);
        
        // Count opening and closing tags for indentation
        int open_tag_count = count_opening_tags(tmp_line);
        int close_tag_count = count_closing_tags(tmp_line);

        // Adjust indentation level based on tags in the current line
        if (is_opening_tag(line) && !is_closing_tag(line)) {
            indent_level++;
        }

        // Indent and write the line to the output file
        indent_line(line, indent_level);
        fprintf(output_file, "%s", line);
        
        // Adjust the indent level for the next iteration
        indent_level -= close_tag_count;
    }
}

void indent_line(char *line, int indent_level) {
    char indent[MAX_INDENT];
    memset(indent, ' ', sizeof(indent) - 1);
    indent[indent_level] = '\0'; // Terminate string after indentation

    // Prepend the indent to the line
    // We can choose to shift lines instead of reallocating memory
    memmove(line + indent_level, line, strlen(line) + 1); // Move line content
    memcpy(line, indent, indent_level); // Copy indent at the beginning
}

bool is_opening_tag(const char *line) {
    return (strstr(line, "<") && strstr(line, ">"));
}

bool is_closing_tag(const char *line) {
    return (strstr(line, "</") && strstr(line, ">"));
}

int count_opening_tags(const char *line) {
    int count = 0;
    const char *p = line;
    while ((p = strstr(p, "<")) != NULL) {
        if (*(p + 1) != '/') {
            count++;
        }
        p++; // Move past this tag
    }
    return count;
}

int count_closing_tags(const char *line) {
    int count = 0;
    const char *p = line;
    while ((p = strstr(p, "</")) != NULL) {
        count++;
        p += 2; // Move past this closing tag
    }
    return count;
}