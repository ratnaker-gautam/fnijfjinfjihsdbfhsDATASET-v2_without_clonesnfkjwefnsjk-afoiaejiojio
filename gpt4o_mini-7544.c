//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants for formatting
#define MAX_BUFFER 1024
#define INDENTATION_LEVEL 4

void beautifyHTML(char *inputHTML, char *outputHTML);
void addIndentation(char *outputHTML, int level);
void processTag(char *tag, FILE *outputFile, int *indentLevel);
void printIndentation(FILE *outputFile, int level);
int isSelfClosingTag(const char *tag);
int isTag(const char *token);
void trimNewline(char *str);

// Array of self-closing tags
const char *selfClosingTags[] = {
    "area", "base", "br", "col", "embed", "hr", "img", "input", "keygen", "link",
    "meta", "param", "source", "track", "wbr", NULL
};

// Array of void tags (self-closing)
const char *voidTags[] = {
    "script", "style", NULL
};

int main() {
    FILE *inputFile;
    FILE *outputFile;
    char inputFileName[MAX_BUFFER] = "input.html";
    char outputFileName[MAX_BUFFER] = "output.html";
    char inputBuffer[MAX_BUFFER];

    inputFile = fopen(inputFileName, "r");
    if (!inputFile) {
        perror("Failed to open input file");
        return EXIT_FAILURE;
    }

    outputFile = fopen(outputFileName, "w");
    if (!outputFile) {
        perror("Failed to open output file");
        fclose(inputFile);
        return EXIT_FAILURE;
    }

    fprintf(outputFile, "<!DOCTYPE html>\n");

    while (fgets(inputBuffer, MAX_BUFFER, inputFile)) {
        char outputBuffer[MAX_BUFFER];
        beautifyHTML(inputBuffer, outputBuffer);
        fprintf(outputFile, "%s", outputBuffer);
    }

    fclose(inputFile);
    fclose(outputFile);
    printf("Beautification complete: %s created.\n", outputFileName);

    return EXIT_SUCCESS;
}

void beautifyHTML(char *inputHTML, char *outputHTML) {
    char *token;
    int indentLevel = 0;

    // Initialize output
    strcpy(outputHTML, "");

    // Tokenize input HTML
    token = strtok(inputHTML, "<>");
    while (token) {
        if (isTag(token)) {
            char tag[MAX_BUFFER];
            snprintf(tag, sizeof(tag), "<%s>", token);
            processTag(tag, stdout, &indentLevel);
        } else {
            strcat(outputHTML, token);
            strcat(outputHTML, "\n");
        }
        token = strtok(NULL, "<>");
    }
}

void processTag(char *tag, FILE *outputFile, int *indentLevel) {
    if (tag[1] == '/') { // Closing tag
        (*indentLevel)--;
        printIndentation(outputFile, *indentLevel);
        fprintf(outputFile, "%s\n", tag);
        return;
    }

    if (isSelfClosingTag(tag + 1)) {
        printIndentation(outputFile, *indentLevel);
        fprintf(outputFile, "%s\n", tag);
        return;
    }

    printIndentation(outputFile, *indentLevel);
    fprintf(outputFile, "%s\n", tag);
    
    (*indentLevel)++;
}

void printIndentation(FILE *outputFile, int level) {
    for (int i = 0; i < level * INDENTATION_LEVEL; i++) {
        fputc(' ', outputFile);
    }
}

int isSelfClosingTag(const char *tag) {
    for (int i = 0; selfClosingTags[i] != NULL; i++) {
        if (strcmp(tag, selfClosingTags[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int isTag(const char *token) {
    if (token[0] == '\0') return 0;
    return 1; // Simple check assuming all non-empty tokens are tags for demonstration
}

void trimNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}