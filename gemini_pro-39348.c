//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma warning (disable:4996)

void beautifyHTML(char *input) {
    char *output = malloc(strlen(input) * 4);
    int outputPos = 0;
    char *indent = malloc(1);
    *indent = '\0'; // Indentation starts as none
    int indentLevel = 0;
    char lastChar = '\0';
    char lastLastChar = '\0';
    int inTag = 0;
    int inAttribute = 0;
    char *attributeName = NULL;
    char *attributeValue = NULL;
    for (int i = 0; i < strlen(input); i++) {
        char c = input[i];
        if (c == '<') {
            output[outputPos++] = c;
            inTag = 1;
        } else if (c == '>') {
            output[outputPos++] = c;
            if (inAttribute) {
                inAttribute = 0;
                attributeValue = NULL;
            }
            inTag = 0;
            if (lastChar != '/' && lastLastChar != '/') {
                indentLevel++;
                realloc(indent, indentLevel + 1);
                for (int j = 0; j < indentLevel; j++) {
                    indent[j] = '\t';
                }
                indent[indentLevel] = '\0';
            }
        } else if (c == '/') {
            output[outputPos++] = c;
            if (lastChar == '/') {
                indentLevel--;
                realloc(indent, indentLevel + 1);
                for (int j = 0; j < indentLevel; j++) {
                    indent[j] = '\t';
                }
                indent[indentLevel] = '\0';
            }
        } else if (c == '"') {
            if (inTag && inAttribute) {
                if (!attributeValue) {
                    attributeValue = input + i + 1;
                } else {
                    *attributeValue = '\0';
                    inAttribute = 0;
                    attributeValue = NULL;
                }
            } else if (inTag) {
                inAttribute = 1;
                attributeName = input + i + 1;
            }
            output[outputPos++] = c;
        } else if (c == ' ' && inTag && !inAttribute) {
            output[outputPos++] = c;
            if (attributeValue) {
                *attributeValue = '\0';
                inAttribute = 0;
                attributeValue = NULL;
            }
            if (attributeName) {
                *attributeName = '\0';
                attributeName = NULL;
            }
        } else if (inTag && !inAttribute) {
            output[outputPos++] = c;
            if (attributeValue) {
                *attributeValue = '\0';
                inAttribute = 0;
                attributeValue = NULL;
            }
            if (attributeName) {
                *attributeName = '\0';
                attributeName = NULL;
            }
        } else {
            if (lastChar == '\n') {
                output[outputPos++] = '\n';
                output[outputPos++] = *indent;
            }
            output[outputPos++] = c;
        }
        lastLastChar = lastChar;
        lastChar = c;
    }
    output[outputPos] = '\0';
    printf("%s", output);
    free(output);
    free(indent);
}

int main() {
    char *input = "<html>\n<head>\n<title>Multiplayer HTML Beautifier</title>\n</head>\n<body>\n<h1>Welcome to the Multiplayer HTML Beautifier!</h1>\n<p>This program will beautify your HTML code by adding proper indentation and line breaks.</p>\n<form action=\"/beautify\" method=\"post\">\n<textarea name=\"html\" rows=\"10\" cols=\"50\"></textarea>\n<input type=\"submit\" value=\"Beautify\">\n</form>\n</body>\n</html>";
    beautifyHTML(input);
    return 0;
}