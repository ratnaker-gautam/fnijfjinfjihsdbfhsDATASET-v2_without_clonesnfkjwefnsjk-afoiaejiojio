//Falcon-180B DATASET v1.0 Category: File handling ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 100
#define MAX_FILE_SIZE 100000

typedef struct {
    char filename[100];
    FILE *file;
    int lines_count;
    char lines[MAX_FILE_SIZE][MAX_LINE_SIZE];
} File;

void init_file(File *file, char *filename) {
    strcpy(file->filename, filename);
    file->file = fopen(filename, "r");
    if (file->file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }
    file->lines_count = 0;
}

void read_file(File *file) {
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file->file)!= NULL) {
        strcpy(file->lines[file->lines_count++], line);
    }
}

void close_file(File *file) {
    fclose(file->file);
}

void print_file(File *file) {
    for (int i = 0; i < file->lines_count; i++) {
        printf("%s", file->lines[i]);
    }
}

void write_to_file(File *file, char *line) {
    if (file->lines_count >= MAX_FILE_SIZE) {
        printf("Error: File is full\n");
        return;
    }
    strcpy(file->lines[file->lines_count++], line);
}

int main() {
    File file;
    init_file(&file, "example.txt");
    read_file(&file);
    print_file(&file);
    write_to_file(&file, "Hello, world!");
    print_file(&file);
    close_file(&file);
    return 0;
}