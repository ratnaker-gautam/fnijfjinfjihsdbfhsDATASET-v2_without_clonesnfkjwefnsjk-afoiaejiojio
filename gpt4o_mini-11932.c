//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 50
#define FILENAME_LENGTH 256
#define FILE_CONTENT_LENGTH 1024

typedef struct {
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int is_open;
} File;

typedef struct {
    File files[MAX_FILES];
    int count;
} FileSystem;

void init_file_system(FileSystem *fs) {
    fs->count = 0;
}

int create_file(FileSystem *fs, const char *name) {
    if (fs->count >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return -1;
    }
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return -1;
        }
    }
    strncpy(fs->files[fs->count].name, name, FILENAME_LENGTH);
    fs->files[fs->count].content[0] = '\0'; // Initialize content
    fs->files[fs->count].is_open = 0; // File is closed by default
    fs->count++;
    printf("File '%s' created successfully.\n", name);
    return 0;
}

int delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->count - 1; j++) {
                fs->files[j] = fs->files[j + 1]; // Shift files left
            }
            fs->count--;
            printf("File '%s' deleted successfully.\n", name);
            return 0;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1;
}

void list_files(const FileSystem *fs) {
    printf("Listing files:\n");
    for (int i = 0; i < fs->count; i++) {
        printf(" - %s\n", fs->files[i].name);
    }
    if (fs->count == 0) {
        printf("No files found.\n");
    }
}

int open_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].is_open = 1;
            printf("File '%s' opened.\n", name);
            return 0;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1;
}

int close_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].is_open = 0;
            printf("File '%s' closed.\n", name);
            return 0;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1;
}

int read_file(const FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            if (fs->files[i].is_open) {
                printf("Contents of file '%s':\n%s\n", name, fs->files[i].content);
                return 0;
            } else {
                printf("Error: File '%s' is not open.\n", name);
                return -1;
            }
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1;
}

int write_to_file(FileSystem *fs, const char *name, const char *content) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            if (fs->files[i].is_open) {
                strncpy(fs->files[i].content, content, FILE_CONTENT_LENGTH);
                printf("Content written to file '%s'.\n", name);
                return 0;
            } else {
                printf("Error: File '%s' is not open.\n", name);
                return -1;
            }
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1;
}

int main() {
    FileSystem fs;
    init_file_system(&fs);

    create_file(&fs, "test.txt");
    list_files(&fs);

    open_file(&fs, "test.txt");
    write_to_file(&fs, "test.txt", "Hello World!");
    read_file(&fs, "test.txt");

    close_file(&fs, "test.txt");
    delete_file(&fs, "test.txt");
    list_files(&fs);

    return 0;
}