//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_CODE_LENGTH 10240

void check_syntax(const char *code);
int is_valid_identifier(const char *token);
void print_error(int line_number, const char *message);

int main() {
    char code[MAX_CODE_LENGTH];
    printf("Enter C code (end with a single line 'END'):\n");

    int line_number = 1;
    while (1) {
        char line[MAX_LINE_LENGTH];
        fgets(line, MAX_LINE_LENGTH, stdin);
        if (strcmp(line, "END\n") == 0) break;
        strcat(code, line);
    }

    check_syntax(code);
    return 0;
}

void check_syntax(const char *code) {
    char *token;
    char *code_copy = strdup(code); // Duplicate the code to manipulate it
    const char delimiters[] = " \t\n();{}[];,";
    int line_number = 1;

    token = strtok(code_copy, delimiters);
    while (token != NULL) {
        // Check for identifiers
        if (is_valid_identifier(token)) {
            // Additional checks (like reserved keywords) can be implemented here
        } else if (strcmp(token, "#include") == 0) {
            // Placeholder for preprocessor directives handling
        } else {
            print_error(line_number, "Invalid syntax or unrecognized token");
        }

        // Check for new line in the original code
        if (strchr(code, '\n')) {
            line_number++;
        }
        token = strtok(NULL, delimiters);
    }

    free(code_copy);
}

int is_valid_identifier(const char *token) {
    if (!isalpha(token[0]) && token[0] != '_') return 0; // Must start with a letter or underscore

    for (size_t i = 1; i < strlen(token); i++) {
        if (!isalnum(token[i]) && token[i] != '_') {
            return 0; // Invalid character found
        }
    }
    return 1; // Valid identifier
}

void print_error(int line_number, const char *message) {
    printf("Error on line %d: %s\n", line_number, message);
}