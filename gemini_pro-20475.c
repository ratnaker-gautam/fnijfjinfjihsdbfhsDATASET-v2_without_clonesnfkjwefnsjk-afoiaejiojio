//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: cheerful
// Let's embark on a coding adventure to parse C syntax with a touch of whimsy!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Our trusty sentinel to mark the end of our syntactic expedition
#define END_OF_LINE '\0'

// Function Declarations:

bool is_whitespace(char c);
char* skip_whitespace(char* ptr);
bool is_identifier_start(char c);
char* parse_identifier(char* ptr, char* buf, int buf_size);
bool is_operator(char c);
bool is_keyword(char* str);
bool is_number(char c);
char* parse_number(char* ptr, char* buf, int buf_size);
void parse_statement(char* ptr);
void print_parse_tree(char* root, int level);

// Function Definitions:

bool is_whitespace(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }
char* skip_whitespace(char* ptr) { while (is_whitespace(*ptr)) ptr++; return ptr; }
bool is_identifier_start(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }
char* parse_identifier(char* ptr, char* buf, int buf_size) {
    int i = 0;
    while (is_identifier_start(*ptr) || (*ptr >= '0' && *ptr <= '9')) {
        if (i < buf_size - 1) buf[i++] = *ptr; // Bounded enthusiasm: don't overflow the buffer!
        ptr++;
    }
    buf[i] = END_OF_LINE; // Mark the end of our identifier
    return ptr;
}
bool is_operator(char c) { return c == '+' || c == '-' || c == '*' || c == '/' || c == '=' || c == '<' || c == '>'; }
bool is_keyword(char* str) { return strcmp(str, "if") == 0 || strcmp(str, "else") == 0 || strcmp(str, "while") == 0 || strcmp(str, "for") == 0 || strcmp(str, "int") == 0 || strcmp(str, "float") == 0; }
bool is_number(char c) { return c >= '0' && c <= '9' || c == '.'; }
char* parse_number(char* ptr, char* buf, int buf_size) {
    int i = 0;
    while (is_number(*ptr)) {
        if (i < buf_size - 1) buf[i++] = *ptr; // Keep our digits in check
        ptr++;
    }
    buf[i] = END_OF_LINE; // Signal the end of our numeric voyage
    return ptr;
}
void parse_statement(char* ptr) {
    char buf[128]; // Ample space for our syntactic adventures
    ptr = skip_whitespace(ptr);

    // Embark on our identifier quest
    if (is_identifier_start(*ptr)) {
        ptr = parse_identifier(ptr, buf, sizeof(buf));
        printf("Identifier: %s\n", buf);
    }
    // Encounter an operator? Let's tango!
    else if (is_operator(*ptr)) {
        printf("Operator: %c\n", *ptr);
        ptr++;
    }
    // Is it a keyword? We've struck gold!
    else if (is_keyword(ptr)) {
        printf("Keyword: %s\n", ptr);
        ptr += strlen(ptr);
    }
    // A number? Let's count our blessings
    else if (is_number(*ptr)) {
        ptr = parse_number(ptr, buf, sizeof(buf));
        printf("Number: %s\n", buf);
    }
    // Syntax gone awry? We wave our magic wand
    else {
        printf("Unexpected character: %c\n", *ptr);
        ptr++;
    }
}
void print_parse_tree(char* root, int level) {
    if (root == NULL) return;

    // Indent for readability
    for (int i = 0; i < level; i++) printf("  ");

    printf("%s\n", root);

    // Recursively explore our parse tree
    if (strcmp(root, "Identifier") == 0) {
        print_parse_tree("Identifier", level + 1);
    } else if (strcmp(root, "Operator") == 0) {
        print_parse_tree("Operator", level + 1);
    } else if (strcmp(root, "Keyword") == 0) {
        print_parse_tree("Keyword", level + 1);
    } else if (strcmp(root, "Number") == 0) {
        print_parse_tree("Number", level + 1);
    }
}

int main() {
    char code[] = "int a = 10; if (a > 5) { a = 20; }"; // Our code snippet to parse

    printf("Parsing code: %s\n", code);

    char* ptr = code; // Let the parsing commence!

    while (*ptr != END_OF_LINE) {
        parse_statement(ptr);
        ptr = skip_whitespace(ptr);
    }

    // Let's visualize our parse tree!
    printf("Parse Tree:\n");
    print_parse_tree("Root", 0);

    return 0;
}