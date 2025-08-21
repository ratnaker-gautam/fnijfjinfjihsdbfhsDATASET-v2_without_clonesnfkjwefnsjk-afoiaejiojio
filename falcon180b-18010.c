//Falcon-180B DATASET v1.0 Category: File handling ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_LENGTH 1024
#define MAX_LINE_LENGTH 80

typedef struct {
    char filename[MAX_FILE_LENGTH];
    FILE *fp;
    int line_count;
    char line[MAX_LINE_LENGTH];
} File;

void init_file(File *file, char *filename) {
    strcpy(file->filename, filename);
    file->fp = fopen(filename, "r");
    if (file->fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }
    file->line_count = 0;
    memset(file->line, 0, MAX_LINE_LENGTH);
}

void close_file(File *file) {
    fclose(file->fp);
    memset(file, 0, sizeof(File));
}

int read_line(File *file) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file->fp))!= EOF && ch!= '\n') {
        if (i >= MAX_LINE_LENGTH - 1) {
            printf("Error: Line too long (max %d characters)\n", MAX_LINE_LENGTH);
            exit(1);
        }
        file->line[i++] = ch;
    }
    file->line[i] = '\0';
    file->line_count++;
    return i;
}

int main() {
    File file1;
    init_file(&file1, "file1.txt");
    int line_count = 0;
    while (read_line(&file1) > 0) {
        printf("%d: %s\n", line_count++, file1.line);
    }
    close_file(&file1);

    return 0;
}