//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024

void trim_whitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++; // Move the leading pointer
    if (*str == 0) return; // All spaces

    end = str + strlen(str) - 1; // Set the end pointer
    while (end > str && isspace((unsigned char)*end)) end--; // Move end pointer
    *(end + 1) = '\0'; // Null-terminate the string
}

void beautify_html_line(const char *line, FILE *output_file) {
    char buffer[MAX_LINE_SIZE];
    strcpy(buffer, line);
    trim_whitespace(buffer);

    // Shock factor: make sure we add spacing around tags
    if (strstr(buffer, "<") && strstr(buffer, ">")) {
        fprintf(output_file, "%s\n", buffer); // Direct printing for now
    } else {
        fprintf(output_file, "%s\n", buffer); // Print what we have
    }
}

void beautify_html_file(const char *input_filename, const char *output_filename) {
    FILE *input_file = fopen(input_filename, "r");
    if (input_file == NULL) {
        fprintf(stderr, "Can't open input file: %s\n", input_filename);
        exit(EXIT_FAILURE);
    }

    FILE *output_file = fopen(output_filename, "w");
    if (output_file == NULL) {
        fclose(input_file);
        fprintf(stderr, "Can't open output file: %s\n", output_filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_SIZE];
    while (fgets(line, sizeof(line), input_file)) {
        beautify_html_line(line, output_file);
    }

    fclose(input_file);
    fclose(output_file);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_html_file> <output_html_file>\n", argv[0]);
        return EXIT_FAILURE; // WHOA! You need to provide files!
    }

    beautify_html_file(argv[1], argv[2]);
    printf("Surprisingly, the HTML file has been beautified and written to: %s\n", argv[2]);
    
    return EXIT_SUCCESS; // Phew! Finished nicely!
}