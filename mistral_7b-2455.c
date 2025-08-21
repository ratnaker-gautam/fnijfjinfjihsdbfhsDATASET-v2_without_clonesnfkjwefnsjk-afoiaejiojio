//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define KEYWORDS_COUNT 32
#define KEYWORDS_LENGTHS_ARRAY_SIZE KEYWORDS_COUNT

// Array of C keywords and their lengths
const char* keywords[KEYWORDS_COUNT] = {
    "auto", "break", "case", "char", "const", "continue",
    "default", "do", "double", "else", "enum", "extern",
    "float", "for", "goto", "if", "int", "long",
    "register", "return", "short", "signed", "sizeof", "static",
    "struct", "switch", "typedef", "union", "unsigned", "void",
    "volatile", "while"
};

int main(int argc, char* argv[]) {
    FILE* file;
    char line[MAX_LINE_LENGTH];
    size_t keyword_length;
    size_t line_length;
    int line_number = 1;
    int keyword_counter[KEYWORDS_COUNT] = {0};

    if (argc != 2) {
        printf("Usage: %s <C source file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        line_length = strlen(line);

        for (size_t i = 0; i < line_length; i++) {
            if (isalnum(line[i])) { // Only process alphanumeric characters
                size_t keyword_index = 0;
                int is_keyword = 1;

                while (is_keyword && keyword_index < KEYWORDS_COUNT) {
                    keyword_length = strlen(keywords[keyword_index]);

                    if (i + keyword_length > line_length) { // Check if the keyword fits in the line
                        is_keyword = 0;
                        continue;
                    }

                    if (strncmp(line + i, keywords[keyword_index], keyword_length) != 0) { // Compare the substring with the keyword
                        is_keyword = 0;
                    }

                    i += keyword_length; // Move the index to the end of the keyword or the next character
                    i++; // Skip the next character (it might be a space or another alphanumeric character)
                }

                if (is_keyword) { // If the substring is a keyword, increment its counter
                    keyword_counter[keyword_index]++;
                }
            }
        }

        line_number++;
    }

    fclose(file);

    // Print the results
    for (size_t i = 0; i < KEYWORDS_COUNT; i++) {
        printf("%s: %d\n", keywords[i], keyword_counter[i]);
    }

    return 0;
}