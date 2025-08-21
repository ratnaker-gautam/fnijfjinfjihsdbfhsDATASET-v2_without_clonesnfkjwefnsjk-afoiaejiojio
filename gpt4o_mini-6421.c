//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define TAB_SIZE 4

// Function prototypes
void beautifyHtml(char* line);
void addSpaces(char* line, int numSpaces);
void printIndented(char* line, int indentLevel);
void processHtmlFile(const char* filename);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Wow! You need to provide a filename!\n");
        printf("Usage: %s <html_file>\n", argv[0]);
        return 1;
    }
    
    const char* filename = argv[1];
    processHtmlFile(filename);
    
    printf("Surprisingly successful beautification of %s completed!\n", filename);
    return 0;
}

void processHtmlFile(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Oh no! Unable to open file %s!\n", filename);
        exit(1);
    }
    
    char line[MAX_LINE_LENGTH];
    int indentLevel = 0;

    // Read each line of the file
    while (fgets(line, sizeof(line), file)) {
        char* trimmedLine = line;
        // Trim whitespace from both ends
        while (isspace((unsigned char)*trimmedLine)) trimmedLine++;
        if (strcmp(trimmedLine, "") == 0) {
            continue;  // Skip empty lines
        }

        // Check for the opening and closing tags
        if (strstr(trimmedLine, "</") == trimmedLine) {
            indentLevel--;  // Decrease indent for closing tags
        }
        
        printIndented(trimmedLine, indentLevel);
        
        if (strstr(trimmedLine, "<") == trimmedLine && strstr(trimmedLine, "/") == NULL) {
            indentLevel++;  // Increase indent for opening tags
        }
    }

    fclose(file);
}

void printIndented(char* line, int indentLevel) {
    addSpaces(line, indentLevel * TAB_SIZE);
    printf("%s", line);
}

void addSpaces(char* line, int numSpaces) {
    char spaces[TAB_SIZE + 1];
    memset(spaces, ' ', TAB_SIZE);
    spaces[TAB_SIZE] = '\0';  // Null-terminate the string

    // Create a new string with the leading spaces
    char indentedLine[MAX_LINE_LENGTH];
    snprintf(indentedLine, sizeof(indentedLine), "%*s%s", numSpaces, "", line);
    
    // Print the indented line
    printf("%s", indentedLine);
}