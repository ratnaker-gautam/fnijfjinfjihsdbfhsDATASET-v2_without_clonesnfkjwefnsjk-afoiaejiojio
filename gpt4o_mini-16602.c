//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define INDENTATION_SPACES 2

// Function to trim leading and trailing whitespace from a string
char* trim_whitespace(char* str) {
    char* end;
    while(isspace((unsigned char)*str)) str++;
    if(*str == 0) return str;
  
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;

    return str;
}

// Function to check if a character is a HTML tag
bool is_html_tag(const char* line) {
    return (line[0] == '<' && line[strlen(line) - 1] == '>');
}

// Function to add indentation to a line
void add_indentation(char* line, int indent_level) {
    char indent[INDENTATION_SPACES + 1];
    memset(indent, ' ', INDENTATION_SPACES);
    indent[INDENTATION_SPACES] = '\0';
    
    for (int i = 0; i < indent_level; i++) {
        printf("%s", indent);
    }
    printf("%s\n", line);
}

// Function to beautify a HTML file
void beautify_html(const char* input_file, const char* output_file) {
    FILE* input = fopen(input_file, "r");
    if (!input) {
        fprintf(stderr, "Could not open input file: %s\n", input_file);
        return;
    }
    
    FILE* output = fopen(output_file, "w");
    if (!output) {
        fclose(input);
        fprintf(stderr, "Could not open output file: %s\n", output_file);
        return;
    }

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;

    while (fgets(line, sizeof(line), input)) {
        char* trimmed_line = trim_whitespace(line);
        
        if (is_html_tag(trimmed_line)) {
            if (strstr(trimmed_line, "</") == trimmed_line) {
                indent_level--;
            }
            add_indentation(trimmed_line, indent_level);
            
            if (strstr(trimmed_line, "<") == trimmed_line && strstr(trimmed_line, "/") == NULL) {
                indent_level++;
            }
        } else {
            add_indentation(trimmed_line, indent_level);
        }
    }

    fclose(input);
    fclose(output);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file.html> <output_file.html>\n", argv[0]);
        return 1;
    }

    beautify_html(argv[1], argv[2]);
    
    printf("HTML beautification complete!\n");
    return 0;
}