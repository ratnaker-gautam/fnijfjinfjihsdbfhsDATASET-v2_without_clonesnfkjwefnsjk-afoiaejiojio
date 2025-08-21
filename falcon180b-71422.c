//Falcon-180B DATASET v1.0 Category: File handling ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_FILE_SIZE 1000000

typedef struct {
    char *filename;
    FILE *fp;
    size_t size;
    char *data;
} File;

File *open_file(const char *filename) {
    File *file = malloc(sizeof(File));
    if (file == NULL) {
        printf("Error: could not allocate memory for file struct.\n");
        exit(1);
    }

    file->filename = strdup(filename);
    file->fp = fopen(filename, "r");
    if (file->fp == NULL) {
        printf("Error: could not open file '%s'.\n", filename);
        free(file->filename);
        free(file);
        exit(1);
    }

    fseek(file->fp, 0, SEEK_END);
    file->size = ftell(file->fp);
    rewind(file->fp);

    file->data = malloc(file->size + 1);
    if (file->data == NULL) {
        printf("Error: could not allocate memory for file data.\n");
        fclose(file->fp);
        free(file->filename);
        free(file);
        exit(1);
    }

    fread(file->data, file->size, 1, file->fp);
    file->data[file->size] = '\0';

    return file;
}

void close_file(File *file) {
    if (file == NULL) {
        return;
    }

    fclose(file->fp);
    free(file->data);
    free(file->filename);
    free(file);
}

char *read_line(File *file) {
    char *line = NULL;
    size_t len = 0;

    while (fgets(file->data + file->size, MAX_LINE_SIZE, file->fp)!= NULL) {
        len = strlen(file->data + file->size);
        if (len > 0 && file->data[file->size + len - 1] == '\n') {
            file->size += len;
            line = file->data + file->size - len;
            break;
        } else if (len >= MAX_LINE_SIZE) {
            printf("Error: line exceeds maximum length of %zu bytes.\n", MAX_LINE_SIZE);
            close_file(file);
            exit(1);
        }
    }

    return line;
}

int main() {
    File *file = NULL;
    char *line;

    file = open_file("example.txt");
    if (file == NULL) {
        return 1;
    }

    while ((line = read_line(file))!= NULL) {
        printf("%s", line);
    }

    close_file(file);
    return 0;
}