//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define INDENT_SIZE 4

void beautify_html(const char *input_path, const char *output_path);
void write_line(FILE *output_file, const char *line, int indent_level);
void process_file(FILE *input_file, FILE *output_file);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.html> <output.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautify_html(argv[1], argv[2]);

    return EXIT_SUCCESS;
}

void beautify_html(const char *input_path, const char *output_path) {
    FILE *input_file = fopen(input_path, "r");
    if (!input_file) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    FILE *output_file = fopen(output_path, "w");
    if (!output_file) {
        perror("Error opening output file");
        fclose(input_file);
        exit(EXIT_FAILURE);
    }

    process_file(input_file, output_file);

    fclose(input_file);
    fclose(output_file);
}

void write_line(FILE *output_file, const char *line, int indent_level) {
    for (int i = 0; i < indent_level; ++i) {
        fprintf(output_file, "%s", (i == indent_level - 1 ? "" : "    "));
    }
    fprintf(output_file, "%s\n", line);
}

void process_file(FILE *input_file, FILE *output_file) {
    char buffer[BUFFER_SIZE];
    int indent_level = 0;
    int in_tag = 0;

    while (fgets(buffer, BUFFER_SIZE, input_file)) {
        char *ptr = buffer;
        
        while (*ptr) {
            if (*ptr == '<') {
                if (*(ptr + 1) == '/') {
                    // Closing tag
                    indent_level--;
                    while (*ptr && *ptr != '>') ptr++; // move to the end of the tag
                    in_tag = 0;
                } else {
                    // Opening tag
                    if (!in_tag) {
                        write_line(output_file, "", indent_level);
                        in_tag = 1;
                    }
                    while (*ptr && *ptr != '>') ptr++; // move to the end of the tag
                    indent_level++;
                }
            } else if (*ptr == '>') {
                // End of tag
                in_tag = 0;
            } else {
                // Regular character
                char temp[BUFFER_SIZE];
                int i = 0;
                while (*ptr && *ptr != '<') {
                    temp[i++] = *ptr++;
                }
                temp[i] = '\0';
                write_line(output_file, temp, indent_level);
            }

            if (*ptr) ptr++;
        }
    }
}