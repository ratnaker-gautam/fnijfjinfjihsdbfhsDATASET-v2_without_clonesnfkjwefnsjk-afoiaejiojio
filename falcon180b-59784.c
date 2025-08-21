//Falcon-180B DATASET v1.0 Category: File handling ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char *filename;
    FILE *fp;
    int line_num;
    char line[MAX_LINE_LENGTH];
} File;

void open_file(File *file, const char *filename) {
    file->filename = strdup(filename);
    file->fp = fopen(filename, "r");
    if (file->fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }
    file->line_num = 0;
}

void close_file(File *file) {
    fclose(file->fp);
    free((void *)file->filename);
}

char *read_line(File *file) {
    char *result = fgets(file->line, MAX_LINE_LENGTH, file->fp);
    if (result == NULL) {
        printf("Error reading line from file %s\n", file->filename);
        exit(1);
    }
    file->line_num++;
    return result;
}

void print_file(File *file) {
    printf("File: %s\n", file->filename);
    printf("Line number: %d\n", file->line_num);
    printf("Line: %s\n", file->line);
}

int main() {
    File file;
    open_file(&file, "example.txt");
    while (1) {
        char *line = read_line(&file);
        if (line == NULL) {
            break;
        }
        printf("Line %d: %s\n", file.line_num, line);
    }
    close_file(&file);
    return 0;
}