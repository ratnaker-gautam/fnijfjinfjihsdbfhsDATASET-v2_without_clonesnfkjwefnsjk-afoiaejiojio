//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SYSTEM_SIZE 1000
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

typedef struct {
    File files[MAX_FILE_SYSTEM_SIZE];
    int num_files;
} FileSystem;

void create_file(FileSystem* fs, char* name, int size, char* content) {
    if (fs->num_files >= MAX_FILE_SYSTEM_SIZE) {
        printf("Error: File system is full.\n");
        return;
    }

    File* file = &fs->files[fs->num_files];
    strncpy(file->name, name, MAX_FILE_NAME_LENGTH);
    file->size = size;
    strncpy(file->content, content, MAX_FILE_SIZE);

    fs->num_files++;
}

void delete_file(FileSystem* fs, char* name) {
    int i;
    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            memset(&fs->files[i], 0, sizeof(File));
            fs->num_files--;
            return;
        }
    }

    printf("Error: File not found.\n");
}

void list_files(FileSystem* fs) {
    printf("Files:\n");
    int i;
    for (i = 0; i < fs->num_files; i++) {
        printf("%s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

void read_file(FileSystem* fs, char* name, char* buffer, int size) {
    int i;
    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            int file_size = fs->files[i].size;
            if (size > file_size) {
                size = file_size;
            }

            strncpy(buffer, fs->files[i].content, size);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void write_file(FileSystem* fs, char* name, char* content, int size) {
    int i;
    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            if (size > fs->files[i].size) {
                printf("Error: File is too large.\n");
                return;
            }

            strncpy(fs->files[i].content, content, size);
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    FileSystem fs;
    memset(&fs, 0, sizeof(FileSystem));

    create_file(&fs, "test.txt", 10, "Hello, world!");
    list_files(&fs);

    read_file(&fs, "test.txt", "buffer", 100);
    printf("Buffer: %s\n", "buffer");

    write_file(&fs, "test.txt", "Hello, C programming!", 23);
    list_files(&fs);

    delete_file(&fs, "test.txt");
    list_files(&fs);

    return 0;
}