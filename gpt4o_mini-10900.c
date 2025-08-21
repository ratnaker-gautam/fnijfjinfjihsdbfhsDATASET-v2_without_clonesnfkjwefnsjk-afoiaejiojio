//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 4

// Function declarations
void beautifyHTML(char *filename);
void writeToFile(const char *filename, const char *content);
void indentLine(char *line, int indentLevel);
void trimWhitespace(char *line);
void processTag(char *line, int *indentLevel, int *inTag);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautifyHTML(argv[1]);
    return EXIT_SUCCESS;
}

void beautifyHTML(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    char output[MAX_LINE_LENGTH * 100] = ""; // Buffer for beautified HTML
    int indentLevel = 0;  // To track indent level
    int inTag = 0;        // To determine if currently processing a tag

    while (fgets(line, sizeof(line), file)) {
        trimWhitespace(line);
        processTag(line, &indentLevel, &inTag);

        // If line hasn't changed (e.g., it's an empty line), skip indention
        if (line[0] == '\0') {
            continue;
        }

        // Indent and append to output
        indentLine(line, indentLevel);
        strcat(output, line);
        strcat(output, "\n");
    }

    fclose(file);
    writeToFile("beautified_output.html", output);
    printf("Beautified HTML output written to beautified_output.html\n");
}

void writeToFile(const char *filename, const char *content) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Unable to write to file");
        exit(EXIT_FAILURE);
    }
    fputs(content, file);
    fclose(file);
}

void indentLine(char *line, int indentLevel) {
    if (indentLevel <= 0) {
        return; // No indention needed for top-level or negative levels
    }

    char indentedLine[MAX_LINE_LENGTH] = "";
    for (int i = 0; i < indentLevel * INDENT_SIZE; i++) {
        strcat(indentedLine, " ");
    }
    
    strcat(indentedLine, line);
    strcpy(line, indentedLine); // Copy back the indented line
}

void trimWhitespace(char *line) {
    char *end;

    // Trim leading space
    while (isspace((unsigned char)*line)) line++;

    // Trim trailing space
    end = line + strlen(line) - 1;
    while (end > line && isspace((unsigned char)*end)) end--;

    *(end + 1) = '\0'; // Null terminate after the last non-space character
}

void processTag(char *line, int *indentLevel, int *inTag) {
    char *openingTagStart = strchr(line, '<');
    char *closingTagEnd = strchr(line, '>');

    // If we find an opening tag
    if (openingTagStart) {
        if (*(openingTagStart + 1) == '/') {
            // Closing tag detected
            (*indentLevel)--; // Decrease indent level
            *inTag = 1;
        } else {
            // Opening tag detected
            *inTag = 0;
            (*indentLevel)++;
        }
    } 

    // If we find a closing tag, we may want to increment indent level after
    if (closingTagEnd) {
        // When closing tag is found, we don't increment now, as it's already handled
        // but will be balanced after this line is processed
    }

    // Correct indent level to not go negative
    if (*indentLevel < 0) {
        *indentLevel = 0;
    }
}