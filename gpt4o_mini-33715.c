//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024
#define MAX_OUTPUT 4096

void beautify_html(const char *input, char *output) {
    int indent_level = 0;
    char buffer[MAX_BUFFER];
    int pos = 0;
    
    for (int i = 0; i < strlen(input); i++) {
        char current_char = input[i];
        
        // Handling opening tags
        if (current_char == '<' && input[i + 1] != '/') {
            // Add indentation before the tag
            for (int j = 0; j < indent_level; j++) {
                output[pos++] = ' ';
            }
            output[pos++] = '<';
            while (current_char != '>') {
                output[pos++] = current_char;
                current_char = input[++i];
            }
            output[pos++] = '>';
            output[pos++] = '\n';
            indent_level++;
        } 
        
        // Handling closing tags
        else if (current_char == '<' && input[i + 1] == '/') {
            indent_level--; // Decrease indentation level
            // Add indentation before the tag
            for (int j = 0; j < indent_level; j++) {
                output[pos++] = ' ';
            }
            output[pos++] = '<';
            while (current_char != '>') {
                output[pos++] = current_char;
                current_char = input[++i];
            }
            output[pos++] = '>';
            output[pos++] = '\n';
        } 
        
        // Handling content
        else {
            output[pos++] = current_char;
        }
    }
    
    output[pos] = '\0';
}

void read_input_file(const char *filename, char *data) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }
    
    size_t bytes_read = fread(data, sizeof(char), MAX_OUTPUT, file);
    data[bytes_read] = '\0'; // Null-terminate the string
    fclose(file);
}

void write_output_file(const char *filename, const char *data) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Unable to open file for writing");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "%s", data);
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.html> <output.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char html_data[MAX_OUTPUT] = {0};
    char beautified_html[MAX_OUTPUT] = {0};

    read_input_file(argv[1], html_data);
    
    beautify_html(html_data, beautified_html);
    
    write_output_file(argv[2], beautified_html);
    
    printf("HTML beautification complete. Output written to %s\n", argv[2]);
    
    return EXIT_SUCCESS;
}