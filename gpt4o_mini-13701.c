//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024

// Function prototypes
void beautify_html(const char *input_file, const char *output_file);
void add_indent(char *output, int indent_level);
int is_tag(char ch);
void process_tag(char *line, char *output, int *indent_level);

// This little helper function just checks if the character is an HTML tag
int is_tag(char ch) {
    return ch == '<' || ch == '>';
}

// Get ready, brace yourself for some serious beautification!
void beautify_html(const char *input_file, const char *output_file) {
    FILE *input = fopen(input_file, "r");
    if (!input) {
        printf("Oops! Couldn't find the file %s. Maybe it is hiding?\n", input_file);
        return;
    }

    FILE *output = fopen(output_file, "w");
    if (!output) {
        printf("Oh no! Can't create the output file %s. Permission issues? 😱\n", output_file);
        fclose(input);
        return;
    }

    char line[BUFFER_SIZE];
    char output_line[BUFFER_SIZE];
    int indent_level = 0;

    printf("Starting beautification! Let's get this HTML looking fabulous! 💅\n");

    // Read the input file line by line
    while (fgets(line, sizeof(line), input)) {
        process_tag(line, output_line, &indent_level);
        
        // Write the beautified line to the output
        fprintf(output, "%s", output_line);
    }

    printf("Beautification complete! Your HTML is now too glam to give a damn! ✨\n");

    fclose(input);
    fclose(output);
}

// This function processes each line and manages indentation like a professional yogi! 🧘‍♂️
void process_tag(char *line, char *output, int *indent_level) {
    char *ptr = line;
    char *out_ptr = output;
    
    // Clear the output line
    out_ptr[0] = '\0';

    while (*ptr) {
        if (is_tag(*ptr)) {
            // Check if it's the opening or closing tag
            if (*(ptr + 1) == '/') {
                (*indent_level)--; // Decrease indent for closing tags
            }

            // Add indentation
            add_indent(out_ptr, *indent_level);
            out_ptr += strlen(out_ptr);
            out_ptr += sprintf(out_ptr, "%s", ptr);

            // Check if it's an opening tag and adjust the indent level
            if (*(ptr + 1) != '/') {
                (*indent_level)++;
            }

            // Move the pointer past the tag
            while (*ptr && !isspace(*ptr)) {
                ptr++;
            }
        } else {
            *out_ptr++ = *ptr++;  // Just copy normal characters
        }
    }

    *out_ptr = '\0'; // Null terminate the output line

    // Just in case you forgot, let's add a newline for good measure!
    if (strlen(output) > 0) {
        strcat(output, "\n");
    }
}

// Just add some spacey wacey indentation
void add_indent(char *output, int indent_level) {
    for (int i = 0; i < indent_level; i++) {
        strcat(output, "    "); // 4 spaces for that extra glam
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Hey there! You need to provide me with an input and an output file! 🗂️\n");
        return EXIT_FAILURE;
    }

    beautify_html(argv[1], argv[2]);

    return EXIT_SUCCESS;
}