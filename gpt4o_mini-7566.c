//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_SIZE 50
#define FILE_CONTENT_SIZE 256

typedef struct {
    char name[FILENAME_SIZE];
    char content[FILE_CONTENT_SIZE];
    int in_use;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void init_file_system(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].in_use = 0;
    }
}

int create_file(FileSystem *fs, const char *name) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return -1;
    }
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].in_use == 0) {
            strcpy(fs->files[i].name, name);
            fs->files[i].in_use = 1;
            fs->file_count++;
            printf("File '%s' created.\n", name);
            return 0;
        }
    }
    return -1;
}

int delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].in_use && strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].in_use = 0;
            fs->file_count--;
            printf("File '%s' deleted.\n", name);
            return 0;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1;
}

int write_to_file(FileSystem *fs, const char *name, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].in_use && strcmp(fs->files[i].name, name) == 0) {
            strncpy(fs->files[i].content, content, FILE_CONTENT_SIZE);
            printf("Content written to file '%s'.\n", name);
            return 0;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1;
}

int read_from_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].in_use && strcmp(fs->files[i].name, name) == 0) {
            printf("Content of file '%s': %s\n", name, fs->files[i].content);
            return 0;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1;
}

void list_files(FileSystem *fs) {
    printf("Listing all files:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].in_use) {
            printf(" - %s\n", fs->files[i].name);
        }
    }
}

int main() {
    FileSystem fs;
    init_file_system(&fs);

    create_file(&fs, "file1.txt");
    write_to_file(&fs, "file1.txt", "Hello, World!");
    read_from_file(&fs, "file1.txt");

    create_file(&fs, "file2.txt");
    write_to_file(&fs, "file2.txt", "This is a simulation.");
    read_from_file(&fs, "file2.txt");

    list_files(&fs);

    delete_file(&fs, "file1.txt");
    list_files(&fs);

    delete_file(&fs, "file3.txt"); // testing deletion of non-existing file

    return 0;
}