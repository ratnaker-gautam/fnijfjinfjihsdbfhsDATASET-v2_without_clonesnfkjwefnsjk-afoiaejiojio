//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 80

typedef struct {
    char* text;
    int length;
} TextLine;

void generateASCIIArt(TextLine textLines[], int numLines) {
    int maxTextLength = 0;
    for (int i = 0; i < numLines; i++) {
        if (textLines[i].length > maxTextLength) {
            maxTextLength = textLines[i].length;
        }
    }

    for (int i = 0; i < numLines; i++) {
        int spacesToAdd = maxTextLength - textLines[i].length;
        printf("%s%*s\n", textLines[i].text, spacesToAdd, "");
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    int numLines = 0;
    TextLine textLines[100];

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        int lineLength = strlen(line);
        if (lineLength > 0 && line[lineLength - 1] == '\n') {
            line[lineLength - 1] = '\0';
            lineLength--;
        }

        textLines[numLines].text = strdup(line);
        textLines[numLines].length = lineLength;
        numLines++;

        if (numLines >= 100) {
            printf("Error: too many lines in input file.\n");
            exit(1);
        }
    }

    fclose(inputFile);

    generateASCIIArt(textLines, numLines);

    for (int i = 0; i < numLines; i++) {
        free(textLines[i].text);
    }

    return 0;
}