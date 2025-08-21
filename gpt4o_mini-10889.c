//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENTATION 10

void beautify_html(FILE *input_file, FILE *output_file) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    
    while (fgets(line, sizeof(line), input_file)) {
        char *ptr = line;
        int line_length = strlen(line);

        // Print opening tags with indentation
        if (strstr(line, "<html>") || strstr(line, "<body>")) {
            fprintf(output_file, "%*s%s", indent_level * 2, "", line);
            indent_level++;
        } else if (strstr(line, "</html>") || strstr(line, "</body>")) {
            indent_level--;
            fprintf(output_file, "%*s%s", indent_level * 2, "", line);
        } else if (strstr(line, "<") && !strstr(line, "</")) {
            fprintf(output_file, "%*s%s", indent_level * 2, "", line);
            indent_level++;
        } else if (strstr(line, "</")) {
            indent_level--;
            fprintf(output_file, "%*s%s", indent_level * 2, "", line);
        } else {
            // Print non-tag lines
            fprintf(output_file, "%*s%s", indent_level * 2, "", line);
        }
    }
}

void print_usage() {
    printf("Welcome to the Happy HTML Beautifier! 🌈✨\n");
    printf("Usage: ./html_beautifier <input_file.html> <output_file.html>\n");
    printf("Let's make your HTML beautiful and tidy! 🎉\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage();
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        perror("Error creating output file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    beautify_html(input_file, output_file);

    fclose(input_file);
    fclose(output_file);
    
    printf("Your HTML has been beautified! Check out %s for the lovely output! 🌟💖\n", argv[2]);
    return EXIT_SUCCESS;
}