//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define MAX_LINES 100

char* trim_whitespace(char *str);
void parse_line(const char *line, int line_number);
void analyze_syntax(const char *line, int line_number);
void print_syntax_error(const char *line, int line_number, const char *error_msg);
void display_usage();

int main(int argc, char *argv[]) {
    if (argc != 2) {
        display_usage();
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return 1;
    }

    char line[MAX_LENGTH];
    int line_count = 0;

    while (fgets(line, sizeof(line), file)) {
        line_count++;
        parse_line(line, line_count);
    }

    fclose(file);
    return 0;
}

void display_usage() {
    printf("Usage: syntax_parser <filename>\n");
}

void parse_line(const char *line, int line_number) {
    char *trimmed_line = trim_whitespace((char *)line);
    analyze_syntax(trimmed_line, line_number);
}

char* trim_whitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++; // Skip leading whitespace

    if (*str == 0)  // All spaces?
        return str;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--; // Trim trailing whitespace

    end[1] = '\0'; // Null terminate
    return str;
}

void analyze_syntax(const char *line, int line_number) {
    // Simple analysis for demonstration
    if (strstr(line, "int") != NULL && !strstr(line, ";")) {
        print_syntax_error(line, line_number, "Missing semicolon at the end of the line.");
    }
    else if (strstr(line, "{") != NULL && strstr(line, "}") == NULL) {
        print_syntax_error(line, line_number, "Missing closing brace.");
    }
    else {
        printf("Line %d: Syntax is valid.\n", line_number);
    }
}

void print_syntax_error(const char *line, int line_number, const char *error_msg) {
    printf("Error on line %d: %s\n", line_number, error_msg);
    printf("Offending line: %s", line);
}