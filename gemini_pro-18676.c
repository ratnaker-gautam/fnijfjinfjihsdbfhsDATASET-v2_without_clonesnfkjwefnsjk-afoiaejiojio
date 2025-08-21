//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 1024
#define MAX_FILE_SIZE 1024 * 1024

typedef struct {
    char name[256];
    unsigned long long size;
    unsigned char data[MAX_FILE_SIZE];
} file_t;

typedef struct {
    file_t files[MAX_FILES];
    unsigned long long num_files;
} file_system_t;

file_system_t fs;

void init_file_system() {
    fs.num_files = 0;
}

int create_file(const char *name, unsigned long long size) {
    if (fs.num_files >= MAX_FILES) {
        return -1;
    }

    file_t *file = &fs.files[fs.num_files++];

    strcpy(file->name, name);
    file->size = size;

    return 0;
}

int write_file(const char *name, const unsigned char *data, unsigned long long size) {
    file_t *file = NULL;

    for (unsigned long long i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            file = &fs.files[i];
            break;
        }
    }

    if (file == NULL) {
        return -1;
    }

    if (size > file->size) {
        return -1;
    }

    memcpy(file->data, data, size);

    return 0;
}

int read_file(const char *name, unsigned char *data, unsigned long long size) {
    file_t *file = NULL;

    for (unsigned long long i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            file = &fs.files[i];
            break;
        }
    }

    if (file == NULL) {
        return -1;
    }

    if (size > file->size) {
        return -1;
    }

    memcpy(data, file->data, size);

    return 0;
}

int delete_file(const char *name) {
    file_t *file = NULL;

    for (unsigned long long i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            file = &fs.files[i];
            break;
        }
    }

    if (file == NULL) {
        return -1;
    }

    for (unsigned long long i = file - fs.files; i < fs.num_files - 1; i++) {
        fs.files[i] = fs.files[i + 1];
    }

    fs.num_files--;

    return 0;
}

int main() {
    init_file_system();

    create_file("file1", 1024);
    write_file("file1", "Hello, world!", 12);

    unsigned char data[12];
    read_file("file1", data, 12);

    printf("%s\n", data);

    delete_file("file1");

    return 0;
}