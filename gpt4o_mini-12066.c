//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256

// Function prototypes
void trim_whitespace(char *str);
int is_valid_c_syntax(const char *line);

// Main Function
int main() {
    char line[MAX_LINE_LENGTH];
    printf("🌟 Welcome to the C Syntax Parser! 🌟\n");
    printf("Enter a C statement (or 'exit' to quit):\n");

    while (1) {
        // Read input line
        printf("> ");
        fgets(line, sizeof(line), stdin);
        trim_whitespace(line);

        // Exit condition
        if (strcmp(line, "exit") == 0) {
            printf("🚀 Thank you for using the C Syntax Parser! Goodbye! 👋\n");
            break;
        }

        // Check the validity of the C statement
        if (is_valid_c_syntax(line)) {
            printf("✨ Valid C statement! 🥳\n");
        } else {
            printf("❌ Oops! Invalid C statement. Try again! 😅\n");
        }
    }
    return 0;
}

// Function to trim leading and trailing whitespace
void trim_whitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++; // Trim left
    if (*str == 0)  // All spaces?
        return;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--; // Trim right
    *(end + 1) = '\0'; // Null terminate
}

// Function that checks for a very basic C syntax
int is_valid_c_syntax(const char *line) {
    // Simple checks for common syntax
    // Validations for variable declarations
    if (strstr(line, "int ") || strstr(line, "float ") || strstr(line, "char ")) {
        if (strchr(line, ';') != NULL) {
            return 1; // Valid declaration
        }
    }

    // Validations for function definitions
    if (strstr(line, "void ") && strstr(line, "(") && strstr(line, ")") && strchr(line, '{')) {
        return 1; // Valid function declaration
    }

    // You can add more checks here for valid statements, e.g., ifs, loops, etc.
    
    return 0; // If none of the validations pass
}