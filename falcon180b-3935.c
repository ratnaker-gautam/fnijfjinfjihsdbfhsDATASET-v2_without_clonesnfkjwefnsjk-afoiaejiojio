//Falcon-180B DATASET v1.0 Category: File handling ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_FILE_NAME_LENGTH 100

typedef struct {
    char *filename;
    FILE *file_ptr;
    int line_count;
} File;

void init_file(File *file) {
    file->filename = NULL;
    file->file_ptr = NULL;
    file->line_count = 0;
}

int open_file(File *file, const char *filename) {
    file->filename = strdup(filename);
    file->file_ptr = fopen(filename, "r");
    if (file->file_ptr == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return 1;
    }
    return 0;
}

int close_file(File *file) {
    if (fclose(file->file_ptr)!= 0) {
        printf("Error: Could not close file\n");
        return 1;
    }
    file->filename = NULL;
    file->file_ptr = NULL;
    return 0;
}

int read_line(File *file, char *line) {
    if (fgets(line, MAX_LINE_LENGTH, file->file_ptr) == NULL) {
        printf("Error: Could not read line from file\n");
        return 1;
    }
    file->line_count++;
    return 0;
}

int count_words(const char *line) {
    int count = 0;
    char *word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

int main() {
    File file;
    init_file(&file);
    if (open_file(&file, "example.txt")!= 0) {
        return 1;
    }
    char line[MAX_LINE_LENGTH];
    while (read_line(&file, line) == 0) {
        int word_count = count_words(line);
        printf("Line %d has %d words\n", file.line_count, word_count);
    }
    close_file(&file);
    return 0;
}