//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 10

void beautify_html(FILE *input, FILE *output) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    char indent[MAX_INDENT + 1];

    while (fgets(line, sizeof(line), input)) {
        // Strip the newline character
        line[strcspn(line, "\n")] = 0;

        // Check for opening tags
        if (strstr(line, "<") && !strstr(line, "/")) {
            // Increase indentation before printing the line
            snprintf(indent, sizeof(indent), "%*s", indent_level * 2, "");
            fprintf(output, "%s%s\n", indent, line);
            indent_level++;
        } 
        // Check for closing tags
        else if (strstr(line, "</")) {
            indent_level--;
            snprintf(indent, sizeof(indent), "%*s", indent_level * 2, "");
            fprintf(output, "%s%s\n", indent, line);
        } 
        // Regular lines
        else {
            snprintf(indent, sizeof(indent), "%*s", indent_level * 2, "");
            fprintf(output, "%s%s\n", indent, line);
        }
        
    }
}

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

    printf("Beautification complete. Output saved to %s\n", argv[2]);
    return 0;
}