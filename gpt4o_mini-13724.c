//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

// Function to trim whitespace from the beginning and end of a string
char *trim_whitespace(char *str) {
    char *end;

    // Trim leading space
    while (*str == ' ') str++;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && *end == ' ') end--;

    // Null terminate after the last non-space character
    *(end + 1) = '\0';
    
    return str;
}

// Function to check if the string has valid C syntax
int is_valid_c_syntax(const char *line) {
    // A very simplistic check for C syntax
    if (strstr(line, "int") || strstr(line, "return") || strstr(line, "{") || strstr(line, "}")) {
        return 1; // Basic check just for fun!
    }
    return 0;
}

// Function to parse input code line by line
void parse_code(const char *code) {
    char *lines[MAX_LINES];
    char *temp_code = strdup(code);  // Duplicate the code to avoid modifying the original
    char *line = strtok(temp_code, "\n");
    int line_count = 0;

    printf("🎉 Code Parsing Wizard Initialized! 🎉\n\n");

    while (line != NULL && line_count < MAX_LINES) {
        lines[line_count++] = trim_whitespace(line);
        line = strtok(NULL, "\n");
    }

    printf("🚀 Let the parsing commence! 🚀\n");
    for (int i = 0; i < line_count; i++) {
        printf("Analyzing Line %d: \"%s\"\n", i + 1, lines[i]);
        if (is_valid_c_syntax(lines[i])) {
            printf("✔️ Line %d is valid C syntax!\n\n", i + 1);
        } else {
            printf("❌ Oh no! Line %d seems to have invalid C syntax! Let's work on that!\n\n", i + 1);
        }
    }
    
    free(temp_code);  // Free allocated memory
    printf("🎊 Parsing complete! 🎊\n");
}

int main() {
    const char *sample_code = 
        "int main() {\n"
        "    printf(\"Hello, World!\\n\");\n"
        "    return 0;\n"
        "}\n"
        "void greet() {\n"
        "    // This is a comment\n"
        "    printf(\"Welcome to C Programming!\\n\");\n"
        "}\n"
        "let's make some fun c syntax here!\n"; // Intentionally poor C syntax

    parse_code(sample_code);

    return 0;
}