//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT_LEVEL 10

typedef struct {
    int indentLevel;
    char output[MAX_LINE_LENGTH];
} Formatter;

void initFormatter(Formatter *formatter) {
    formatter->indentLevel = 0;
    memset(formatter->output, 0, MAX_LINE_LENGTH);
}

void adjustIndentation(Formatter *formatter) {
    for (int i = 0; i < formatter->indentLevel; i++) {
        strcat(formatter->output, "    "); // 4 spaces per indent level
    }
}

void processLine(Formatter *formatter, const char *line) {
    char trimmedLine[MAX_LINE_LENGTH];
    int length = strlen(line);
    
    // Trim whitespace from both ends
    int start = 0;
    while (start < length && (line[start] == ' ' || line[start] == '\t')) start++;
    
    int end = length - 1;
    while (end >= start && (line[end] == ' ' || line[end] == '\t' || line[end] == '\n')) end--;
    
    strncpy(trimmedLine, line + start, end - start + 1);
    trimmedLine[end - start + 1] = '\0'; // Null-terminate the trimmed string

    if (strcmp(trimmedLine, "{") == 0) {
        adjustIndentation(formatter);
        strcat(formatter->output, "{\n");
        formatter->indentLevel++;
    } else if (strcmp(trimmedLine, "}") == 0) {
        formatter->indentLevel--;
        adjustIndentation(formatter);
        strcat(formatter->output, "}\n");
    } else if (strlen(trimmedLine) > 0) {
        adjustIndentation(formatter);
        strcat(formatter->output, trimmedLine);
        strcat(formatter->output, "\n");
    }
}

void beautifyHTML(const char *inputFile, const char *outputFile) {
    FILE *inFile = fopen(inputFile, "r");
    if (!inFile) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    FILE *outFile = fopen(outputFile, "w");
    if (!outFile) {
        perror("Error opening output file");
        fclose(inFile);
        exit(EXIT_FAILURE);
    }

    Formatter formatter;
    initFormatter(&formatter);
    
    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), inFile)) {
        processLine(&formatter, line);
    }

    fprintf(outFile, "%s", formatter.output);

    fclose(inFile);
    fclose(outFile);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_html_file> <output_html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautifyHTML(argv[1], argv[2]);
    
    printf("HTML beautification completed. Output stored in %s\n", argv[2]);
    
    return EXIT_SUCCESS;
}