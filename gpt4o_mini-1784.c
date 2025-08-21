//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024
#define INDENT_STEP 4

void beautify_html(const char *input_file, const char *output_file);
void process_line(char *line, FILE *output_fp, int indent_level);
void add_indent(FILE *fp, int level);
int is_empty_line(const char *line);
int is_closing_tag(const char *line);
int is_opening_tag(const char *line);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_html_file> <output_html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
  
    beautify_html(argv[1], argv[2]);
  
    return EXIT_SUCCESS;
}

void beautify_html(const char *input_file, const char *output_file) {
    FILE *input_fp = fopen(input_file, "r");
    if (!input_fp) {
        perror("Failed to open input file");
        exit(EXIT_FAILURE);
    }
  
    FILE *output_fp = fopen(output_file, "w");
    if (!output_fp) {
        perror("Failed to open output file");
        fclose(input_fp);
        exit(EXIT_FAILURE);
    }
  
    char line[BUFFER_SIZE];
    int indent_level = 0;
  
    while (fgets(line, sizeof(line), input_fp)) {
        // Process each line of HTML
        if (!is_empty_line(line)) {
            process_line(line, output_fp, indent_level);
            if (is_opening_tag(line) && !is_closing_tag(line)) {
                indent_level++;
            }
            if (is_closing_tag(line)) {
                indent_level--;
            }
        }
    }
  
    fclose(input_fp);
    fclose(output_fp);
}

void process_line(char *line, FILE *output_fp, int indent_level) {
    // Remove trailing spaces
    char *end = line + strlen(line) - 1;
    while (end > line && isspace((unsigned char)*end)) {
        end--;
    }
    end[1] = '\0';

    // Write indentations
    add_indent(output_fp, indent_level);
    
    // Write the formatted line
    fprintf(output_fp, "%s\n", line);
}

void add_indent(FILE *fp, int level) {
    for (int i = 0; i < level * INDENT_STEP; i++) {
        fputc(' ', fp);
    }
}

int is_empty_line(const char *line) {
    return strlen(line) == 0 || strspn(line, " \t\r\n") == strlen(line);
}

int is_closing_tag(const char *line) {
    return strncmp(line, "</", 2) == 0;
}

int is_opening_tag(const char *line) {
    return strncmp(line, "<", 1) == 0 && !is_closing_tag(line);
}