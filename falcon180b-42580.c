//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 1000

typedef struct {
    char text[MAX_LINE_LENGTH];
    int length;
} Line;

typedef struct {
    Line lines[MAX_NUM_LINES];
    int numLines;
} Text;

void addLine(Text* text, char* line) {
    if (text->numLines >= MAX_NUM_LINES) {
        printf("Error: Maximum number of lines reached.\n");
        return;
    }

    int length = strlen(line);
    if (length >= MAX_LINE_LENGTH) {
        printf("Error: Line too long.\n");
        return;
    }

    strcpy(text->lines[text->numLines].text, line);
    text->lines[text->numLines].length = length;
    text->numLines++;
}

void printText(Text* text) {
    for (int i = 0; i < text->numLines; i++) {
        printf("%s\n", text->lines[i].text);
    }
}

int main() {
    Text text;
    text.numLines = 0;

    FILE* file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        addLine(&text, line);
    }

    fclose(file);

    printText(&text);

    return 0;
}