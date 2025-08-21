//Falcon-180B DATASET v1.0 Category: File handling ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_SIZE 1000
#define MAX_FILE_SIZE 100000

typedef struct {
    char filename[MAX_LINE_SIZE];
    FILE *file;
    int lines;
} File;

void init_file(File *file) {
    file->filename[0] = '\0';
    file->file = NULL;
    file->lines = 0;
}

void open_file(File *file) {
    char *filename = file->filename;
    if (filename[0] == '\0') {
        printf("Error: No filename specified.\n");
        exit(1);
    }
    file->file = fopen(filename, "r");
    if (file->file == NULL) {
        printf("Error: Could not open file '%s'.\n", filename);
        exit(1);
    }
}

void read_file(File *file) {
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file->file)!= NULL) {
        file->lines++;
    }
}

void print_file(File *file) {
    printf("File name: %s\n", file->filename);
    printf("Number of lines: %d\n", file->lines);
}

void close_file(File *file) {
    if (file->file!= NULL) {
        fclose(file->file);
        file->file = NULL;
    }
}

int main() {
    File file;
    init_file(&file);
    open_file(&file);
    read_file(&file);
    print_file(&file);
    close_file(&file);
    return 0;
}