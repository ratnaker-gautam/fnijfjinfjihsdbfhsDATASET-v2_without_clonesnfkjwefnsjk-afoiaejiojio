//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char filename[50];
    char* data;
    int size;
    int ref_count;
} File;

File* open_file(const char* filename) {
    File* file = (File*)malloc(sizeof(File));
    if (file == NULL) {
        return NULL;
    }
    strncpy(file->filename, filename, sizeof(file->filename));
    file->data = NULL;
    file->size = 0;
    file->ref_count = 1;
    return file;
}

int close_file(File* file) {
    if (file == NULL) {
        return -1;
    }
    if (--file->ref_count == 0) {
        free(file->data);
        free(file);
        return 0;
    }
    return 0;
}

int write_file(File* file, const char* data, int size) {
    if (file == NULL || data == NULL) {
        return -1;
    }
    if (file->size + size > 1024 * 1024) {
        return -2;
    }
    if (file->data == NULL) {
        file->data = (char*)malloc(size);
        if (file->data == NULL) {
            return -3;
        }
    }
    strncpy(file->data + file->size, data, size);
    file->size += size;
    return 0;
}

int read_file(File* file, char* data, int size) {
    if (file == NULL || data == NULL) {
        return -1;
    }
    if (file->size < size) {
        return -2;
    }
    if (file->data == NULL) {
        return -3;
    }
    strncpy(data, file->data, size);
    return 0;
}

int main() {
    File* file1 = open_file("file1.txt");
    if (file1 == NULL) {
        printf("Error opening file1.txt\n");
        return 1;
    }
    write_file(file1, "Hello, world!", 13);
    close_file(file1);

    File* file2 = open_file("file2.txt");
    if (file2 == NULL) {
        printf("Error opening file2.txt\n");
        return 1;
    }
    read_file(file2, "data", 13);
    close_file(file2);

    return 0;
}