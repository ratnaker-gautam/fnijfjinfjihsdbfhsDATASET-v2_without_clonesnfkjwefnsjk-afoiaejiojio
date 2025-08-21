//Falcon-180B DATASET v1.0 Category: File handling ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_FILE_NAME_SIZE 100

typedef struct {
    FILE* fp;
    char filename[MAX_FILE_NAME_SIZE];
} File;

int init_file(File* file, const char* filename) {
    strncpy(file->filename, filename, MAX_FILE_NAME_SIZE);
    file->fp = fopen(file->filename, "r");
    if (file->fp == NULL) {
        printf("Error opening file: %s\n", filename);
        return 1;
    }
    return 0;
}

int close_file(File* file) {
    if (fclose(file->fp)!= 0) {
        printf("Error closing file: %s\n", file->filename);
        return 1;
    }
    return 0;
}

int read_line(File* file, char* line, int max_size) {
    char c;
    int i = 0;

    while (i < max_size - 1 && (c = fgetc(file->fp))!= EOF) {
        if (c == '\n') {
            line[i] = '\0';
            break;
        }
        line[i++] = c;
    }

    if (i == 0) {
        printf("Error reading line from file: %s\n", file->filename);
        return 1;
    }

    line[i] = '\0';
    return 0;
}

int main() {
    File file;
    char line[MAX_LINE_SIZE];

    init_file(&file, "example.txt");

    while (read_line(&file, line, MAX_LINE_SIZE) == 0) {
        printf("Line: %s\n", line);
    }

    close_file(&file);

    return 0;
}