//Falcon-180B DATASET v1.0 Category: File handling ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char *filename;
    FILE *file;
    char line[MAX_LINE_LENGTH];
} File;

void init_file(File *file, const char *filename) {
    file->filename = strdup(filename);
    file->file = fopen(filename, "r");
    if (file->file == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        exit(1);
    }
}

void close_file(File *file) {
    if (file->file!= NULL) {
        fclose(file->file);
        free(file->filename);
    }
}

int read_line(File *file) {
    char *newline = NULL;
    size_t line_size = 0;
    ssize_t bytes_read;
    char *line = &file->line[0];

    while ((bytes_read = getline(&line, &line_size, file->file))!= -1) {
        if (line[bytes_read - 1] == '\n') {
            line[--bytes_read] = '\0';
        } else {
            newline = realloc(line, bytes_read + 1);
            if (newline == NULL) {
                fprintf(stderr, "Error: Could not allocate memory\n");
                exit(1);
            }
            line = newline;
            line[bytes_read] = '\0';
        }
        return 1;
    }

    if (ferror(file->file)) {
        fprintf(stderr, "Error: Could not read line from file\n");
        exit(1);
    }

    return 0;
}

int main() {
    File file;
    init_file(&file, "example.txt");

    while (read_line(&file)) {
        for (int i = 0; i < strlen(file.line); i++) {
            if (isalpha(file.line[i])) {
                file.line[i] = toupper(file.line[i]);
            }
        }
        printf("%s\n", file.line);
    }

    close_file(&file);

    return 0;
}