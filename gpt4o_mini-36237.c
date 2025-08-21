//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILENAME 50
#define MAX_CONTENT 256

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    int is_occupied;
} File;

typedef struct {
    File files[MAX_FILES];
} FileSystem;

void initialize_file_system(FileSystem *fs) {
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_occupied = 0; // Mark all files as empty
    }
}

int create_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_occupied == 0) {
            strcpy(fs->files[i].name, filename);
            fs->files[i].is_occupied = 1;
            printf("File '%s' created successfully.\n", filename);
            return 0; // Success
        }
    }
    printf("Error: File system is full. Cannot create more files.\n");
    return -1; // Failure
}

int write_file(FileSystem *fs, const char *filename, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_occupied && strcmp(fs->files[i].name, filename) == 0) {
            strncpy(fs->files[i].content, content, MAX_CONTENT - 1);
            fs->files[i].content[MAX_CONTENT - 1] = '\0'; // Ensure null-termination
            printf("Content written to '%s'.\n", filename);
            return 0; // Success
        }
    }
    printf("Error: File '%s' not found.\n", filename);
    return -1; // Failure
}

int read_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_occupied && strcmp(fs->files[i].name, filename) == 0) {
            printf("Reading from '%s': %s\n", filename, fs->files[i].content);
            return 0; // Success
        }
    }
    printf("Error: File '%s' not found.\n", filename);
    return -1; // Failure
}

int delete_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_occupied && strcmp(fs->files[i].name, filename) == 0) {
            fs->files[i].is_occupied = 0; // Mark as empty
            printf("File '%s' deleted successfully.\n", filename);
            return 0; // Success
        }
    }
    printf("Error: File '%s' not found.\n", filename);
    return -1; // Failure
}

void list_files(FileSystem *fs) {
    printf("List of Files:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_occupied) {
            printf(" - %s\n", fs->files[i].name);
        }
    }
}

int main() {
    FileSystem fs;
    initialize_file_system(&fs);
    
    create_file(&fs, "file1.txt");
    write_file(&fs, "file1.txt", "Hello, this is the first file.");
    read_file(&fs, "file1.txt");
    
    create_file(&fs, "file2.txt");
    write_file(&fs, "file2.txt", "This is the second file content.");
    read_file(&fs, "file2.txt");

    list_files(&fs);

    delete_file(&fs, "file1.txt");
    list_files(&fs);

    return 0;
}