//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_FILE_PATH_LENGTH 512

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_path[MAX_FILE_PATH_LENGTH];
} File;

typedef struct {
    File *files;
    int size;
    int capacity;
} FileSystem;

int hash_function(const char *key) {
    int hash = 0;
    for (int i = 0; key[i]!= '\0'; i++) {
        hash += key[i];
    }
    return hash % MAX_FILE_NAME_LENGTH;
}

void create_file_system(FileSystem *fs, int capacity) {
    fs->capacity = capacity;
    fs->size = 0;
    fs->files = malloc(capacity * sizeof(File));
}

void delete_file_system(FileSystem *fs) {
    free(fs->files);
}

int add_file(FileSystem *fs, const char *file_name, const char *file_path) {
    int index = hash_function(file_name);
    for (int i = 0; i < fs->size; i++) {
        if (strcmp(fs->files[i].file_name, file_name) == 0) {
            strcpy(fs->files[i].file_path, file_path);
            return i;
        }
    }
    if (fs->size == fs->capacity) {
        fs->capacity *= 2;
        File *new_files = realloc(fs->files, fs->capacity * sizeof(File));
        if (new_files == NULL) {
            return -1;
        }
        fs->files = new_files;
    }
    strcpy(fs->files[fs->size].file_name, file_name);
    strcpy(fs->files[fs->size].file_path, file_path);
    fs->size++;
    return fs->size - 1;
}

int open_file(FileSystem *fs, const char *file_name) {
    int index = hash_function(file_name);
    for (int i = 0; i < fs->size; i++) {
        if (strcmp(fs->files[i].file_name, file_name) == 0) {
            printf("File '%s' opened successfully.\n", file_name);
            return i;
        }
    }
    return -1;
}

int delete_file(FileSystem *fs, int index) {
    if (index >= 0 && index < fs->size) {
        strcpy(fs->files[index].file_path, "");
        fs->size--;
    }
    return fs->size;
}

void display_files(FileSystem *fs) {
    printf("Files:\n");
    for (int i = 0; i < fs->size; i++) {
        printf("File '%s' -> '%s'\n", fs->files[i].file_name, fs->files[i].file_path);
    }
}

int main() {
    FileSystem fs;
    create_file_system(&fs, 10);

    add_file(&fs, "file1.txt", "/home/user/documents/file1.txt");
    add_file(&fs, "file2.txt", "/home/user/documents/file2.txt");
    add_file(&fs, "file3.txt", "/home/user/documents/file3.txt");

    display_files(&fs);

    open_file(&fs, "file1.txt");
    printf("Contents of file1.txt:\n");
    printf("Hello World!\n");

    delete_file(&fs, 0);
    delete_file(&fs, 1);

    display_files(&fs);

    return 0;
}