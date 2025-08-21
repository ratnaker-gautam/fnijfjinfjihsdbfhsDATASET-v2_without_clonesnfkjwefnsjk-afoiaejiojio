//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_FILE_NAME 256
#define MAX_BUFFER 4096

typedef struct {
    char *filename;
    int filedes;
} file_t;

void init_file(file_t *file) {
    file->filename = NULL;
    file->filedes = -1;
}

int open_file(file_t *file, const char *filename) {
    if (filename == NULL) {
        printf("Invalid filename\n");
        return -1;
    }

    if ((file->filename = malloc(strlen(filename) + 1)) == NULL) {
        perror("Memory allocation failed");
        return -1;
    }

    strcpy(file->filename, filename);

    if ((file->filedes = open(file->filename, O_RDONLY | O_CREAT, 0644)) == -1) {
        perror("Error opening file");
        free(file->filename);
        return -1;
    }

    return 0;
}

int read_file(file_t *file, char *buffer, int size) {
    if (file->filedes == -1) {
        printf("File not opened\n");
        return -1;
    }

    if (read(file->filedes, buffer, size) != size) {
        perror("Error reading file");
        return -1;
    }

    return 0;
}

int write_file(file_t *file, char *buffer, int size) {
    if (file->filedes == -1) {
        printf("File not opened\n");
        return -1;
    }

    if (write(file->filedes, buffer, size) != size) {
        perror("Error writing file");
        return -1;
    }

    return 0;
}

int close_file(file_t *file) {
    if (file->filedes == -1) {
        printf("File not opened\n");
        return -1;
    }

    if (close(file->filedes) != 0) {
        perror("Error closing file");
        return -1;
    }

    free(file->filename);
    file->filename = NULL;
    file->filedes = -1;

    return 0;
}

int main() {
    file_t file;

    init_file(&file);

    if (open_file(&file, "example.txt") == -1) {
        printf("Error opening file\n");
        return 1;
    }

    char buffer[MAX_BUFFER];
    int size = read_file(&file, buffer, MAX_BUFFER);

    if (size == -1) {
        printf("Error reading file\n");
        return 2;
    }

    printf("Read from file: %s\n", buffer);

    char *new_buffer = "New content";
    int new_size = strlen(new_buffer);

    if (write_file(&file, new_buffer, new_size) == -1) {
        printf("Error writing file\n");
        return 3;
    }

    close_file(&file);

    return 0;
}