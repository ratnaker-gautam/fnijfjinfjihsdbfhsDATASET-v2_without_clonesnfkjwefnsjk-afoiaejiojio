//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT_LEVEL 10

// Function prototypes
void beautify_html(FILE *input_file, FILE *output_file);
void process_line(char *line, FILE *output_file, int *indent_level);
int is_opening_tag(const char *line);
int is_closing_tag(const char *line);
void print_indented_line(FILE *output_file, const char *line, int indent_level);

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.html> <output.html>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) {
        perror("Error opening input file");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (!output_file) {
        perror("Error opening output file");
        fclose(input_file);
        return 1;
    }

    beautify_html(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    printf("HTML beautification completed!\n");
    return 0;
}

void beautify_html(FILE *input_file, FILE *output_file) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;

    while (fgets(line, sizeof(line), input_file)) {
        process_line(line, output_file, &indent_level);
    }
}

void process_line(char *line, FILE *output_file, int *indent_level) {
    // Check if the line contains a closing tag
    if (is_closing_tag(line)) {
        (*indent_level)--;
    }

    // Print the current line with indentation
    print_indented_line(output_file, line, *indent_level);

    // Check if the line contains an opening tag
    if (is_opening_tag(line)) {
        (*indent_level)++;
    }
}

int is_opening_tag(const char *line) {
    return (strstr(line, "<") && !strstr(line, "/>") && !strstr(line, "</"));
}

int is_closing_tag(const char *line) {
    return strstr(line, "</") != NULL;
}

void print_indented_line(FILE *output_file, const char *line, int indent_level) {
    for (int i = 0; i < indent_level; i++) {
        fprintf(output_file, "\t"); // Use tab for indentation
    }
    fprintf(output_file, "%s", line);
}