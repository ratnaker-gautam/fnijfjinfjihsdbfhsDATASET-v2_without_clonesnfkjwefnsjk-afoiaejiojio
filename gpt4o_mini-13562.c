//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Function to check if a character is white space
bool isWhitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n';
}

// Function to trim leading and trailing whitespace from a line
void trimWhitespace(char* line) {
    char* start = line;
    while (*start && isWhitespace(*start)) {
        start++;
    }

    char* end = line + strlen(line);
    while (end > start && isWhitespace(*(end - 1))) {
        end--;
    }

    memmove(line, start, end - start);
    line[end - start] = '\0';
}

// Function to beautify a single line of HTML
void beautifyLine(char* line) {
    static const char* indentStr = "    "; // 4 Spaces for indentation
    static int indentLevel = 0;
    
    // Skip empty lines
    if (strlen(line) == 0) {
        return; 
    }

    // Trim whitespace
    trimWhitespace(line);
    
    // Check for opening and closing tags
    if (strstr(line, "<!DOCTYPE") != NULL || strstr(line, "<html") != NULL) {
        printf("%s%s\n", indentStr, line);
        indentLevel++;
    } else if (strstr(line, "</html>") != NULL || strstr(line, "</body>") != NULL) {
        indentLevel--;
        printf("%s%s\n", indentStr, line);
    } else if (strstr(line, "<") != NULL && strstr(line, "/>") == NULL) {
        printf("%s%s\n", indentStr, line);
        indentLevel++;
    } else {
        printf("%s%s\n", indentStr, line);
    }

    if (strstr(line, "</") != NULL) {
        indentLevel--;
    }
}

// Function to beautify the entire HTML file
void beautifyHTML(const char* inputFilePath) {
    FILE* inputFile = fopen(inputFilePath, "r");
    if (!inputFile) {
        fprintf(stderr, "Error: Could not open file %s.\n", inputFilePath);
        exit(EXIT_FAILURE);
    }

    char line[256];
    while (fgets(line, sizeof(line), inputFile)) {
        beautifyLine(line);
    }

    fclose(inputFile);
}

// Main function
int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input.html>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    printf("✨ HTML Beautifier - Transforming your HTML! ✨\n\n");
    beautifyHTML(argv[1]);
    printf("\n🎉 Beautification Complete! 🎉\n");

    return 0;
}