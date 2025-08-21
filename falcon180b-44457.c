//Falcon-180B DATASET v1.0 Category: File handling ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_FILE_SIZE 1024*1024

typedef struct {
    char *filename;
    FILE *file;
    int line_count;
} File;

void init_file(File *file, char *filename) {
    file->filename = filename;
    file->file = NULL;
    file->line_count = 0;
}

int open_file(File *file) {
    file->file = fopen(file->filename, "r");
    if (file->file == NULL) {
        printf("Error: could not open file %s\n", file->filename);
        return 1;
    }
    return 0;
}

int close_file(File *file) {
    if (file->file!= NULL) {
        fclose(file->file);
        file->file = NULL;
    }
    return 0;
}

int read_file(File *file, char *buffer, int max_size) {
    int bytes_read = 0;
    char *line_start = buffer;
    while ((bytes_read < max_size) && (fgets(line_start, max_size - bytes_read, file->file)!= NULL)) {
        bytes_read += strlen(line_start);
        line_start += strlen(line_start);
    }
    buffer[bytes_read] = '\0';
    file->line_count++;
    return bytes_read;
}

int write_file(File *file, char *buffer, int max_size) {
    int bytes_written = 0;
    while ((bytes_written < max_size) && (fputs(buffer, file->file)!= EOF)) {
        bytes_written += strlen(buffer);
    }
    return bytes_written;
}

int main() {
    File file;
    init_file(&file, "example.txt");
    if (open_file(&file)!= 0) {
        return 1;
    }
    char buffer[MAX_LINE_SIZE];
    int bytes_read;
    while ((bytes_read = read_file(&file, buffer, MAX_LINE_SIZE)) > 0) {
        printf("Line %d: %s", file.line_count, buffer);
    }
    if (close_file(&file)!= 0) {
        return 1;
    }
    return 0;
}