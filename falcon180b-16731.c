//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 10000
#define MAX_LINES 1000

typedef struct {
    char text[MAX_CHARS];
    int length;
} Line;

typedef struct {
    Line lines[MAX_LINES];
    int numLines;
} Ebook;

void readEbook(char* filename, Ebook* ebook) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    int lineNum = 0;
    char line[MAX_CHARS];
    while (fgets(line, MAX_CHARS, file)!= NULL) {
        Line newLine;
        strcpy(newLine.text, line);
        newLine.length = strlen(line);
        ebook->lines[lineNum] = newLine;
        ebook->numLines++;
        lineNum++;
    }

    fclose(file);
}

void printEbook(Ebook* ebook) {
    for (int i = 0; i < ebook->numLines; i++) {
        printf("%d: %s\n", i + 1, ebook->lines[i].text);
    }
}

int main() {
    char filename[MAX_CHARS];
    printf("Enter the name of the ebook file: ");
    scanf("%s", filename);

    Ebook ebook;
    readEbook(filename, &ebook);
    printf("The ebook has %d lines:\n", ebook.numLines);
    printEbook(&ebook);

    return 0;
}