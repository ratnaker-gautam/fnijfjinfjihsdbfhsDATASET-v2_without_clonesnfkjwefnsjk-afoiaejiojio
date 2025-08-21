//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

typedef struct {
    char lines[MAX_LINES][MAX_LENGTH];
    int line_count;
} CodeParser;

void init_parser(CodeParser *parser) {
    parser->line_count = 0;
}

void add_line(CodeParser *parser, const char *line) {
    if (parser->line_count < MAX_LINES) {
        strncpy(parser->lines[parser->line_count], line, MAX_LENGTH);
        parser->line_count++;
    } else {
        printf("Error: Maximum line limit reached.\n");
    }
}

int is_valid_c_syntax(const char *line) {
    // A simple syntax check: return 1 if the line ends with a semicolon or is an opening brace
    size_t len = strlen(line);
    return (len > 0 && (line[len - 1] == ';' || line[len - 1] == '{' || line[0] == '#'));
}

void parse_lines(CodeParser *parser) {
    printf("Analyzing the lines of code for syntax validity...\n");
    
    for (int i = 0; i < parser->line_count; i++) {
        if (is_valid_c_syntax(parser->lines[i])) {
            printf("Line %d: Valid Syntax - %s\n", i + 1, parser->lines[i]);
        } else {
            printf("Line %d: Invalid Syntax - %s\n", i + 1, parser->lines[i]);
        }
    }
}

void show_instructions() {
    printf("Welcome to the C Syntax Parser!\n");
    printf("Enter your C code line by line. Type 'exit' to finish and analyze.\n");
}

int main() {
    CodeParser parser;
    init_parser(&parser);
    show_instructions();
    
    char input[MAX_LENGTH];
    
    while (1) {
        printf("Enter a line of C code (or 'exit' to finish): ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove the newline character if present
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        add_line(&parser, input);
    }
    
    parse_lines(&parser);
    return 0;
}