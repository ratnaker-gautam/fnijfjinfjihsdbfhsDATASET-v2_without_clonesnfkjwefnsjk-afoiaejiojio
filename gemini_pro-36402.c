//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1024

struct file_system {
    char files[MAX_FILES][MAX_FILE_SIZE];
    int file_sizes[MAX_FILES];
    int num_files;
};

struct file_system fs;

void init_file_system() {
    fs.num_files = 0;
}

int create_file(char *filename) {
    if (fs.num_files >= MAX_FILES) {
        return -1;
    }

    strcpy(fs.files[fs.num_files], filename);
    fs.file_sizes[fs.num_files] = 0;
    fs.num_files++;

    return 0;
}

int write_to_file(char *filename, char *data, int size) {
    int i;

    for (i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i], filename) == 0) {
            if (fs.file_sizes[i] + size > MAX_FILE_SIZE) {
                return -1;
            }

            memcpy(fs.files[i] + fs.file_sizes[i], data, size);
            fs.file_sizes[i] += size;

            return 0;
        }
    }

    return -1;
}

int read_from_file(char *filename, char *data, int size) {
    int i;

    for (i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i], filename) == 0) {
            if (size > fs.file_sizes[i]) {
                return -1;
            }

            memcpy(data, fs.files[i], size);

            return 0;
        }
    }

    return -1;
}

int delete_file(char *filename) {
    int i;

    for (i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i], filename) == 0) {
            fs.num_files--;
            memmove(fs.files[i], fs.files[i + 1], (fs.num_files - i) * MAX_FILE_SIZE);
            memmove(fs.file_sizes[i], fs.file_sizes[i + 1], (fs.num_files - i) * sizeof(int));

            return 0;
        }
    }

    return -1;
}

int main() {
    init_file_system();

    create_file("myfile.txt");
    write_to_file("myfile.txt", "This is a test", 15);

    char data[MAX_FILE_SIZE];
    read_from_file("myfile.txt", data, MAX_FILE_SIZE);
    printf("%s\n", data);

    delete_file("myfile.txt");

    return 0;
}