//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[32];
    int size;
    char data[MAX_FILE_SIZE];
} File;

typedef struct {
    File files[MAX_FILES];
    int num_files;
} FileSystem;

FileSystem fs;

void init_fs() {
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
        if (!strcmp(fs.files[i].name, name)) {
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
        if (!strcmp(fs.files[i].name, name)) {
            if (fs.files[i].size > size) {
                return -1;
            }

            memcpy(data, fs.files[i].data, fs.files[i].size);

            return fs.files[i].size;
        }
    }

    return -1;
}

int delete_file(char *name) {
    int i;

    for (i = 0; i < fs.num_files; i++) {
        if (!strcmp(fs.files[i].name, name)) {
            fs.num_files--;

            for (int j = i; j < fs.num_files; j++) {
                fs.files[j] = fs.files[j + 1];
            }

            return 0;
        }
    }

    return -1;
}

int main() {
    init_fs();

    create_file("file1.txt");
    write_file("file1.txt", "Hello, world!", 13);

    char data[1024];
    read_file("file1.txt", data, 1024);
    printf("%s\n", data);

    delete_file("file1.txt");

    return 0;
}