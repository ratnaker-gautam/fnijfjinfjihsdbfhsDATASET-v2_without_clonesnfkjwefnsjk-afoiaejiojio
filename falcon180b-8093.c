//Falcon-180B DATASET v1.0 Category: File handling ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME 100

typedef struct {
    char file_name[MAX_FILE_NAME];
    FILE *file;
} File;

void open_file(File *file, const char *file_name) {
    strncpy(file->file_name, file_name, MAX_FILE_NAME);
    file->file = fopen(file->file_name, "w+");
    if (file->file == NULL) {
        printf("Error opening file: %s\n", file->file_name);
        exit(1);
    }
}

void close_file(File *file) {
    if (file->file!= NULL) {
        fclose(file->file);
        file->file = NULL;
    }
}

void write_to_file(File *file, const char *text) {
    if (file->file == NULL) {
        printf("Error writing to file: %s\n", file->file_name);
        exit(1);
    }
    fprintf(file->file, "%s", text);
}

void read_from_file(File *file, char *buffer, int size) {
    if (file->file == NULL) {
        printf("Error reading from file: %s\n", file->file_name);
        exit(1);
    }
    fread(buffer, size, 1, file->file);
}

void recursive_write(File *file, const char *text, int depth) {
    if (depth == 0) {
        write_to_file(file, text);
    } else {
        char buffer[MAX_FILE_NAME];
        snprintf(buffer, MAX_FILE_NAME, "file%d.txt", depth);
        File child_file;
        open_file(&child_file, buffer);
        recursive_write(&child_file, text, depth - 1);
        close_file(&child_file);
    }
}

int main() {
    File file;
    open_file(&file, "file0.txt");
    char text[] = "Hello, world!";
    recursive_write(&file, text, 3);
    close_file(&file);
    return 0;
}