//Falcon-180B DATASET v1.0 Category: File handling ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char *filename;
    FILE *fp;
} file_t;

int open_file(const char *filename, file_t *file) {
    file->fp = fopen(filename, "r");
    if (file->fp == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }
    file->filename = strdup(filename);
    return 0;
}

int close_file(file_t *file) {
    fclose(file->fp);
    free(file->filename);
    return 0;
}

int read_line(file_t *file, char *buffer, int max_length) {
    char c;
    int i = 0;
    while ((c = fgetc(file->fp))!= EOF && i < max_length - 1) {
        buffer[i++] = c;
    }
    buffer[i] = '\0';
    return 0;
}

int write_line(file_t *file, const char *buffer) {
    fprintf(file->fp, "%s", buffer);
    return 0;
}

int main() {
    file_t file;

    open_file("example.txt", &file);

    char buffer[MAX_LINE_LENGTH];
    while (read_line(&file, buffer, MAX_LINE_LENGTH) == 0) {
        printf("%s", buffer);
    }

    write_line(&file, "Hello, world!");

    close_file(&file);

    return 0;
}