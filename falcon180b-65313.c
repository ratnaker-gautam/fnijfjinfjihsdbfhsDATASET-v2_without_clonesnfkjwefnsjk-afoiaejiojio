//Falcon-180B DATASET v1.0 Category: File handling ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000

typedef struct {
    char *filename;
    FILE *file;
    int num_lines;
    char **lines;
} FileData;

// Function to read a file into memory and store its contents in a FileData struct
FileData read_file(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        exit(1);
    }

    FileData data = {.filename = filename,.file = file,.num_lines = 0,.lines = NULL};

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        data.num_lines++;
    }

    rewind(file);
    data.lines = malloc(data.num_lines * sizeof(char *));

    int i = 0;
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        data.lines[i++] = strdup(line);
    }

    fclose(file);
    return data;
}

// Function to print the contents of a FileData struct
void print_file_data(FileData data) {
    printf("Filename: %s\n", data.filename);
    printf("Number of lines: %d\n", data.num_lines);

    for (int i = 0; i < data.num_lines; i++) {
        printf("%d: %s\n", i+1, data.lines[i]);
    }
}

// Function to free the memory used by a FileData struct
void free_file_data(FileData data) {
    for (int i = 0; i < data.num_lines; i++) {
        free(data.lines[i]);
    }
    free(data.lines);
    fclose(data.file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        exit(1);
    }

    char *filename = argv[1];
    FileData data = read_file(filename);
    print_file_data(data);
    free_file_data(data);

    return 0;
}