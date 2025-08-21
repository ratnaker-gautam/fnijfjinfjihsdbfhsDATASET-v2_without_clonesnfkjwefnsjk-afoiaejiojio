//Falcon-180B DATASET v1.0 Category: File handling ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 100
#define MAX_FILE_SIZE 100000

typedef struct {
    char data[MAX_LINE_SIZE];
    int size;
} Line;

typedef struct {
    Line lines[MAX_FILE_SIZE];
    int numLines;
} File;

void initializeFile(File *file) {
    file->numLines = 0;
}

void addLine(File *file, char *line) {
    if (file->numLines == MAX_FILE_SIZE) {
        printf("Error: File is full.\n");
        return;
    }

    strcpy(file->lines[file->numLines].data, line);
    file->lines[file->numLines].size = strlen(line);

    file->numLines++;
}

void printFile(File *file) {
    for (int i = 0; i < file->numLines; i++) {
        printf("%s\n", file->lines[i].data);
    }
}

int main() {
    File file;
    initializeFile(&file);

    char line[MAX_LINE_SIZE];

    while (fgets(line, MAX_LINE_SIZE, stdin)!= NULL) {
        addLine(&file, line);
    }

    printFile(&file);

    return 0;
}