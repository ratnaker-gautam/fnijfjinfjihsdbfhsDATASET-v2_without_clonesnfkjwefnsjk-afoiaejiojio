//Falcon-180B DATASET v1.0 Category: File handling ; Style: complete
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 1000

typedef struct {
    char text[MAX_LINE_LENGTH];
    int line_number;
} Line;

typedef struct {
    FILE *fp;
    int num_lines;
    Line lines[MAX_NUM_LINES];
} File;

void init_file(File *file) {
    file->fp = NULL;
    file->num_lines = 0;
}

int open_file(File *file, const char *filename) {
    file->fp = fopen(filename, "r");
    if (file->fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }
    return 0;
}

int read_file(File *file) {
    int ch;
    int line_number = 1;
    while ((ch = fgetc(file->fp))!= EOF) {
        if (file->num_lines >= MAX_NUM_LINES) {
            printf("Error: too many lines in file\n");
            exit(1);
        }
        strcat(file->lines[file->num_lines].text, &ch);
        if (ch == '\n') {
            file->num_lines++;
            line_number++;
        }
    }
    return 0;
}

int close_file(File *file) {
    fclose(file->fp);
    return 0;
}

int print_file(File *file) {
    int i;
    for (i = 0; i < file->num_lines; i++) {
        printf("Line %d: %s\n", file->lines[i].line_number, file->lines[i].text);
    }
    return 0;
}

int main() {
    File file;
    init_file(&file);
    open_file(&file, "example.txt");
    read_file(&file);
    print_file(&file);
    close_file(&file);
    return 0;
}