//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function prototypes
void indent(int level);
void print_line(char* line);

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE* input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE* output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    int line_number = 0;
    char line[MAX_LINE_LENGTH];
    int in_tag = 0;
    int tag_level = 0;
    int indent_level = 0;

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        line_number++;

        // Remove trailing newline character
        line[strcspn(line, "\n")] = '\0';

        // Check if line contains opening tag
        char* open_tag = strstr(line, "<");
        if (open_tag!= NULL) {
            in_tag = 1;
            tag_level = indent_level;
        }

        // Check if line contains closing tag
        char* close_tag = strstr(line, "</");
        if (close_tag!= NULL) {
            in_tag = 0;
        }

        // Increment indent level for opening tags
        if (in_tag && open_tag!= NULL) {
            indent_level++;
        }

        // Decrement indent level for closing tags
        if (!in_tag && close_tag!= NULL) {
            indent_level--;
        }

        // Print indentation spaces
        for (int i = 0; i < indent_level * 4; i++) {
            fprintf(output_file, " ");
        }

        // Print the line
        fprintf(output_file, "%s", line);

        // Print newline character
        fprintf(output_file, "\n");
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}

// Function to print indentation spaces
void indent(int level) {
    for (int i = 0; i < level * 4; i++) {
        printf(" ");
    }
}

// Function to print a line with proper indentation
void print_line(char* line) {
    printf("%s", line);
}