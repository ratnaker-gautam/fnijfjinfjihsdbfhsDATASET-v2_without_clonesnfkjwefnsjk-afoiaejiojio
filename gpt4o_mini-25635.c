//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void beautifyHTML(const char *inputFile, const char *outputFile);
void handleError(const char *message);
int isWhitespace(char c);
int isHTMLTag(char c);

// Main function to run the beautifier
int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input.html> <output.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautifyHTML(argv[1], argv[2]);
    return EXIT_SUCCESS;
}

// Function to beautify HTML
void beautifyHTML(const char *inputFile, const char *outputFile) {
    FILE *in = fopen(inputFile, "r");
    if (!in) {
        handleError("Could not open input file.");
    }

    FILE *out = fopen(outputFile, "w");
    if (!out) {
        fclose(in);
        handleError("Could not open output file.");
    }

    char c, lastChar = '\0';
    int indentLevel = 0;
    int inTag = 0;

    while ((c = fgetc(in)) != EOF) {
        if (c == '<') {
            inTag = 1;
            fputc(c, out);
            if (lastChar != '\n' && lastChar != '\0') {
                fputc('\n', out);
            }
            for (int i = 0; i < indentLevel; i++) {
                fputc('\t', out);
            }
            if (fgetc(in) == '/') {
                indentLevel--;
            }
            fputc(c, out);
        } else if (c == '>') {
            fputc(c, out);
            inTag = 0;
            if (lastChar != '\n') {
                fputc('\n', out);
            }
            if (strchr("{}", lastChar)) {
                indentLevel++;
            }
        } else {
            if (!inTag && isWhitespace(c)) {
                continue; // ignore whitespaces outside tags
            }
            fputc(c, out);
        }

        lastChar = c;
    }

    fclose(in);
    fclose(out);
    printf("Beautification complete. Output saved to %s\n", outputFile);
}

// Error handling function
void handleError(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

// Check if character is whitespace
int isWhitespace(char c) {
    return (c == ' ' || c == '\t' || c == '\n');
}

// Check if character is part of HTML tag
int isHTMLTag(char c) {
    return (c == '<' || c == '>');
}