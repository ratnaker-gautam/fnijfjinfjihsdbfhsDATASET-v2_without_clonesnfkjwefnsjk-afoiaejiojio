//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 255
#define MAX_FILE_SIZE 1024

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_content[MAX_FILE_SIZE];
    int file_size;
} File;

typedef struct {
    File files[100];
    int num_files;
} FileSystem;

int create_file(FileSystem* fs, char* file_name) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].file_name, file_name) == 0) {
            printf("File already exists.\n");
            return -1;
        }
    }

    strcpy(fs->files[fs->num_files].file_name, file_name);
    fs->files[fs->num_files].file_size = 0;
    fs->num_files++;

    return 0;
}

int open_file(FileSystem* fs, char* file_name) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].file_name, file_name) == 0) {
            return i;
        }
    }

    printf("File not found.\n");
    return -1;
}

int write_to_file(FileSystem* fs, int file_index, char* content) {
    int content_length = strlen(content);

    if (fs->files[file_index].file_size + content_length > MAX_FILE_SIZE) {
        printf("File size limit reached.\n");
        return -1;
    }

    strcat(fs->files[file_index].file_content, content);
    fs->files[file_index].file_size += content_length;

    return 0;
}

int read_from_file(FileSystem* fs, int file_index, char* buffer, int buffer_size) {
    int content_length = fs->files[file_index].file_size;

    if (content_length > buffer_size) {
        printf("Buffer size limit reached.\n");
        return -1;
    }

    strcpy(buffer, fs->files[file_index].file_content);

    return 0;
}

int main() {
    FileSystem fs;
    fs.num_files = 0;

    create_file(&fs, "test.txt");
    open_file(&fs, "test.txt");
    write_to_file(&fs, 0, "Hello, world!");
    read_from_file(&fs, 0, "buffer", 100);

    return 0;
}