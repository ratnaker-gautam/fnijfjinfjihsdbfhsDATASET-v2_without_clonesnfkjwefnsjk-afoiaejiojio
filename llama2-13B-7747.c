//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_INDENT 4

// Function to calculate the indentation level for a given line
int calculate_indentation(const char *line) {
    int i, count = 0;
    for (i = 0; line[i] != '\0'; i++) {
        if (line[i] == ' ') {
            count++;
        } else {
            break;
        }
    }
    return count;
}

// Function to format the HTML code
void format_html(const char *input_file, char *output_file) {
    FILE *input_fp, *output_fp;
    char line[MAX_LINE_LEN];
    char *line_ptr, *output_ptr;
    int line_no = 0;

    // Open input and output files
    input_fp = fopen(input_file, "r");
    if (input_fp == NULL) {
        perror("Error opening input file");
        return;
    }
    output_fp = fopen(output_file, "w");
    if (output_fp == NULL) {
        perror("Error opening output file");
        fclose(input_fp);
        return;
    }

    // Read lines from input file
    while (fgets(line, MAX_LINE_LEN, input_fp) != NULL) {
        // Calculate indentation level
        int indentation = calculate_indentation(line);

        // Format the line
        line_ptr = line;
        output_ptr = output_file;
        while (*line_ptr != '\0') {
            if (*line_ptr == '<') {
                // Start of tag
                *output_ptr = '<';
                output_ptr++;
                line_ptr++;
                while (*line_ptr != '>') {
                    // Write the tag name
                    while (*line_ptr == ' ') {
                        output_ptr++;
                    }
                    *output_ptr = tolower(*line_ptr);
                    output_ptr++;
                    line_ptr++;
                }
                // Write the tag attribute
                while (*line_ptr != '>') {
                    // Skip over attributes
                    if (*line_ptr == ' ' || *line_ptr == '\t') {
                        line_ptr++;
                    } else {
                        break;
                    }
                }
                *output_ptr = '>';
                output_ptr++;
            } else if (*line_ptr == '>') {
                // End of tag
                *output_ptr = '>';
                output_ptr++;
            } else {
                // Write the text
                while (*line_ptr != '\0') {
                    // Skip over whitespace
                    if (*line_ptr == ' ' || *line_ptr == '\t') {
                        line_ptr++;
                    } else {
                        break;
                    }
                }
                // Write the text
                *output_ptr = *line_ptr;
                output_ptr++;
                line_ptr++;
            }
        }
        // Add a newline character
        *output_ptr = '\n';
        output_ptr++;
    }

    // Close the output file
    fclose(output_fp);
}

int main() {
    char input_file[] = "input.html";
    char output_file[] = "output.html";

    // Beautify the HTML code
    format_html(input_file, output_file);

    return 0;
}