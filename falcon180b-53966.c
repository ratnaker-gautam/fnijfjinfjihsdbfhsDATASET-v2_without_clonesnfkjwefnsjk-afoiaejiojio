//Falcon-180B DATASET v1.0 Category: File handling ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *filename;
    FILE *file;
    char buffer[MAX_LINE_LENGTH];
    int line_number;
} File;

void open_file(File *file, const char *filename) {
    file->filename = strdup(filename);
    file->file = fopen(filename, "r");
    if (file->file == NULL) {
        fprintf(stderr, "Error opening file '%s'\n", filename);
        exit(1);
    }
}

int read_line(File *file, char *line) {
    int bytes_read = 0;
    memset(file->buffer, 0, MAX_LINE_LENGTH);
    while (fgets(file->buffer, MAX_LINE_LENGTH, file->file)!= NULL) {
        strncpy(line, file->buffer, MAX_LINE_LENGTH - 1);
        line[MAX_LINE_LENGTH - 1] = '\0';
        bytes_read += strlen(line);
        file->line_number++;
        if (bytes_read >= MAX_LINE_LENGTH) {
            fprintf(stderr, "Line too long in file '%s' at line %d\n", file->filename, file->line_number);
            exit(1);
        }
    }
    return bytes_read;
}

void close_file(File *file) {
    if (file->file!= NULL) {
        fclose(file->file);
    }
    free(file->filename);
}

int main() {
    File my_file;
    char buffer[MAX_LINE_LENGTH];
    open_file(&my_file, "example.txt");
    int bytes_read;
    while ((bytes_read = read_line(&my_file, buffer)) > 0) {
        printf("%s", buffer);
    }
    close_file(&my_file);
    return 0;
}