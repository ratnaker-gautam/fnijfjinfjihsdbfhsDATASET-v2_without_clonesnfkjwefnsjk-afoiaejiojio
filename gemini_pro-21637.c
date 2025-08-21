//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: Dennis Ritchie
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 10000
#define MAX_PATH_LENGTH 100

typedef struct {
    char name[MAX_PATH_LENGTH];
    unsigned int size;
    char data[MAX_FILE_SIZE];
} File;

typedef struct {
    File files[MAX_FILES];
    unsigned int num_files;
} FileSystem;

FileSystem fs;

void init_fs() {
    fs.num_files = 0;
}

int find_file(char *name) {
    for (int i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int create_file(char *name) {
    if (fs.num_files == MAX_FILES) {
        return -1;
    }
    int index = fs.num_files++;
    strcpy(fs.files[index].name, name);
    fs.files[index].size = 0;
    return index;
}

int delete_file(char *name) {
    int index = find_file(name);
    if (index == -1) {
        return -1;
    }
    fs.num_files--;
    for (int i = index; i < fs.num_files; i++) {
        fs.files[i] = fs.files[i+1];
    }
    return 0;
}

int write_file(char *name, char *data, unsigned int size) {
    int index = find_file(name);
    if (index == -1) {
        return -1;
    }
    if (size > MAX_FILE_SIZE) {
        return -1;
    }
    fs.files[index].size = size;
    memcpy(fs.files[index].data, data, size);
    return 0;
}

int read_file(char *name, char *data, unsigned int size) {
    int index = find_file(name);
    if (index == -1) {
        return -1;
    }
    if (size > fs.files[index].size) {
        return -1;
    }
    memcpy(data, fs.files[index].data, size);
    return 0;
}

int main() {
    init_fs();

    int fd = create_file("file1.txt");
    if (fd == -1) {
        printf("Error creating file\n");
        return -1;
    }

    char data[] = "Hello, world!";
    unsigned int size = strlen(data);
    if (write_file("file1.txt", data, size) == -1) {
        printf("Error writing file\n");
        return -1;
    }

    char data2[size];
    if (read_file("file1.txt", data2, size) == -1) {
        printf("Error reading file\n");
        return -1;
    }

    printf("Data read from file: %s\n", data2);

    if (delete_file("file1.txt") == -1) {
        printf("Error deleting file\n");
        return -1;
    }

    return 0;
}