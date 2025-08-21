//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 4

// Function to beautify HTML
void beautify_html(FILE *input_file, FILE *output_file) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int is_in_tag = 0;

    while (fgets(line, sizeof(line), input_file)) {
        char *ptr = line;

        // Iterate through each character of the line
        while (*ptr) {
            // Check for start of a tag
            if (*ptr == '<' && !is_in_tag) {
                is_in_tag = 1;

                // Print the current indentation level
                for (int i = 0; i < indent_level; i++) {
                    fprintf(output_file, " ");
                }
                fprintf(output_file, "%s", ptr);
            } else if (*ptr == '>') { // End of a tag
                fprintf(output_file, "%c\n", *ptr);
                is_in_tag = 0;

                // Check for closing tag
                if (strstr(line, "</") == ptr - 1) {
                    indent_level--;
                } else if (strstr(line, "<") == ptr - 1) {
                    // Do nothing
                } else {
                    indent_level++;
                }
            } else {
                // Print content not in tags
                if (!is_in_tag) {
                    fprintf(output_file, "%c", *ptr);
                }
            }
            ptr++;
        }
    }
}

// Function to display a cheerful message
void display_happy_message() {
    printf("🎉 Welcome to the Happy HTML Beautifier! 🎉\n");
    printf("This program will give your HTML a fresh, beautiful look! 🌟\n\n");
}

int main(int argc, char *argv[]) {
    display_happy_message();

    // Check for proper command line arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input HTML file> <output HTML file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the input file for reading
    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    // Open the output file for writing
    FILE *output_file = fopen(argv[2], "w");
    if (!output_file) {
        perror("Error opening output file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    // Beautify the HTML
    beautify_html(input_file, output_file);

    // Close the files
    fclose(input_file);
    fclose(output_file);

    // Display a cheerful completion message
    printf("\n🎉 Your HTML has been beautified and saved! 🎉\n");
    printf("Check out the output file: %s\n", argv[2]);
    
    return EXIT_SUCCESS;
}