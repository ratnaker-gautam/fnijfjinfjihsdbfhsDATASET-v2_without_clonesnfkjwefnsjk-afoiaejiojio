//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Function prototypes
void beautifyHTML(const char *filename);
void handleIndentation(char *line, int level);
void trimWhitespace(char *line);
bool isOpeningTag(const char *line);
bool isClosingTag(const char *line);
int getTagDepth(const char *line);

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT_LEVEL 10

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautifyHTML(argv[1]);
    return EXIT_SUCCESS;
}

void beautifyHTML(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char beautifiedHTML[MAX_LINE_LENGTH * 100] = ""; // Buffer to hold the beautified HTML
    int indentLevel = 0;

    while (fgets(line, sizeof(line), file)) {
        trimWhitespace(line);

        if (isClosingTag(line)) {
            indentLevel--;
        }

        handleIndentation(line, indentLevel);
        strcat(beautifiedHTML, line);

        if (isOpeningTag(line)) {
            indentLevel++;
        }
    }

    fclose(file);

    // Output beautified HTML to stdout
    printf("%s\n", beautifiedHTML);
}

void handleIndentation(char *line, int level) {
    if (level < 0) {
        level = 0; // Prevent negative indentation
    }

    char indent[MAX_INDENT_LEVEL + 1] = "";
    for (int i = 0; i < level; i++) {
        strcat(indent, "    "); // 4 spaces for each indentation level
    }

    // Prepend indentation to the line
    char temp[MAX_LINE_LENGTH];
    snprintf(temp, sizeof(temp), "%s%s", indent, line);
    strcpy(line, temp);
}

void trimWhitespace(char *line) {
    int start = 0, end = strlen(line) - 1;

    while (line[start] == ' ' || line[start] == '\t') start++;
    while (end >= start && (line[end] == ' ' || line[end] == '\t' || line[end] == '\n')) end--;

    line[end + 1] = '\0'; // Set the new end of the line
    memmove(line, line + start, end - start + 2); // Move the trimmed content
}

bool isOpeningTag(const char *line) {
    return line[0] == '<' && line[1] != '/' && strchr(line, '>') != NULL;
}

bool isClosingTag(const char *line) {
    return line[0] == '<' && line[1] == '/' && strchr(line, '>') != NULL;
}

int getTagDepth(const char *line) {
    int depth = 0;
    for (const char *p = line; *p; p++) {
        if (*p == '<') {
            if (*(p + 1) != '/') {
                depth++;
            } else {
                depth--;
            }
        }
    }
    return depth;
}