//Falcon-180B DATASET v1.0 Category: File handling ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100

typedef struct {
    char *filename;
    char *buffer;
    int line_count;
} File;

void init_file(File *file);
int read_file(File *file);
void print_file(File *file);
void free_file(File *file);

int main() {
    File file;
    init_file(&file);
    if (read_file(&file) == 0) {
        print_file(&file);
        free_file(&file);
        return 0;
    } else {
        printf("Error reading file.\n");
        free_file(&file);
        return 1;
    }
}

void init_file(File *file) {
    file->filename = NULL;
    file->buffer = NULL;
    file->line_count = 0;
}

int read_file(File *file) {
    FILE *fp;
    char ch;
    int len = 0;

    if (file->filename == NULL) {
        printf("Error: filename not set.\n");
        return -1;
    }

    fp = fopen(file->filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        return -2;
    }

    file->buffer = (char *) malloc(MAX_LINE_LENGTH);
    if (file->buffer == NULL) {
        printf("Error: could not allocate memory.\n");
        fclose(fp);
        return -3;
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            if (len >= MAX_LINE_LENGTH - 2) {
                printf("Error: line too long.\n");
                fclose(fp);
                free(file->buffer);
                file->buffer = NULL;
                return -4;
            }
            file->buffer[len++] = toupper(ch);
        } else if (ch == '\n') {
            file->buffer[len] = '\0';
            file->line_count++;
            len = 0;
        }
    }

    if (len > 0) {
        file->buffer[len] = '\0';
        file->line_count++;
    }

    fclose(fp);
    return 0;
}

void print_file(File *file) {
    int i;

    if (file->filename == NULL) {
        printf("Error: filename not set.\n");
        return;
    }

    printf("File: %s\n", file->filename);
    printf("Lines: %d\n", file->line_count);

    for (i = 0; i < file->line_count; i++) {
        printf("%s\n", file->buffer + (i * MAX_LINE_LENGTH));
    }
}

void free_file(File *file) {
    if (file->filename!= NULL) {
        free(file->filename);
        file->filename = NULL;
    }

    if (file->buffer!= NULL) {
        free(file->buffer);
        file->buffer = NULL;
    }
}