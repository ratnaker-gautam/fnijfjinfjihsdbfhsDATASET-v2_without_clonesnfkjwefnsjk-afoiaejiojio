//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define MAX_FILE_CONTENT_LENGTH 256

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
    int size;
    int is_deleted;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize_file_system(FileSystem *fs) {
    fs->file_count = 0;
}

int paranoid_create_file(FileSystem *fs, const char *filename) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached!\n");
        return -1;
    }
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(filename, fs->files[i].name) == 0) {
            printf("Error: File already exists!\n");
            return -1;
        }
    }
    strcpy(fs->files[fs->file_count].name, filename);
    fs->files[fs->file_count].is_deleted = 0;
    fs->files[fs->file_count].size = 0;
    fs->file_count++;
    printf("File '%s' created successfully.\n", filename);
    return 0;
}

int paranoid_delete_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(filename, fs->files[i].name) == 0 && !fs->files[i].is_deleted) {
            fs->files[i].is_deleted = 1;
            printf("File '%s' deleted successfully.\n", filename);
            return 0;
        }
    }
    printf("Error: File '%s' not found or already deleted!\n", filename);
    return -1;
}

int paranoid_write_file(FileSystem *fs, const char *filename, const char *content) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(filename, fs->files[i].name) == 0 && !fs->files[i].is_deleted) {
            strncpy(fs->files[i].content, content, MAX_FILE_CONTENT_LENGTH);
            fs->files[i].size = strlen(content);
            printf("Content written to file '%s'.\n", filename);
            return 0;
        }
    }
    printf("Error: File '%s' not found or deleted!\n", filename);
    return -1;
}

void paranoid_list_files(FileSystem *fs) {
    printf("Listing all files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (!fs->files[i].is_deleted) {
            printf("File: %s, Size: %d bytes\n", fs->files[i].name, fs->files[i].size);
        }
    }
}

void paranoid_read_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(filename, fs->files[i].name) == 0 && !fs->files[i].is_deleted) {
            printf("Content of file '%s': %s\n", filename, fs->files[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found or deleted!\n", filename);
}

void paranoid_clear_files(FileSystem *fs) {
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_deleted) {
            printf("Clearing deleted file '%s' from memory.\n", fs->files[i].name);
            memset(&fs->files[i], 0, sizeof(File));
        }
    }
}

int main() {
    FileSystem fs;
    initialize_file_system(&fs);
    
    paranoid_create_file(&fs, "file1.txt");
    paranoid_write_file(&fs, "file1.txt", "Hello, this is a test file.");
    paranoid_read_file(&fs, "file1.txt");
    
    paranoid_list_files(&fs);
    
    paranoid_delete_file(&fs, "file1.txt");
    paranoid_read_file(&fs, "file1.txt");
    
    paranoid_clear_files(&fs);
    paranoid_list_files(&fs);

    return 0;
}