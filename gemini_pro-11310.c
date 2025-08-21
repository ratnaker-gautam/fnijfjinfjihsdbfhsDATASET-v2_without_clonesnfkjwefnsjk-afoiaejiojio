//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[32];
    int size;
    char data[MAX_FILE_SIZE];
} file_t;

typedef struct {
    file_t files[MAX_FILES];
    int num_files;
} file_system_t;

file_system_t fs;

void init_file_system() {
    fs.num_files = 0;
}

int create_file(char *name) {
    if (fs.num_files >= MAX_FILES) {
        return -1;
    }
    strcpy(fs.files[fs.num_files].name, name);
    fs.files[fs.num_files].size = 0;
    fs.num_files++;
    return 0;
}

int write_file(char *name, char *data, int size) {
    int i;
    for (i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            if (fs.files[i].size + size > MAX_FILE_SIZE) {
                return -1;
            }
            memcpy(fs.files[i].data + fs.files[i].size, data, size);
            fs.files[i].size += size;
            return 0;
        }
    }
    return -1;
}

int read_file(char *name, char *data, int size) {
    int i;
    for (i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            if (size > fs.files[i].size) {
                return -1;
            }
            memcpy(data, fs.files[i].data, size);
            return 0;
        }
    }
    return -1;
}

int delete_file(char *name) {
    int i;
    for (i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            fs.num_files--;
            memmove(&fs.files[i], &fs.files[i + 1], (fs.num_files - i) * sizeof(file_t));
            return 0;
        }
    }
    return -1;
}

int main() {
    init_file_system();
    create_file("file1");
    write_file("file1", "Hello, world!", 13);
    char data[13];
    read_file("file1", data, 13);
    printf("%s\n", data);
    delete_file("file1");
    return 0;
}