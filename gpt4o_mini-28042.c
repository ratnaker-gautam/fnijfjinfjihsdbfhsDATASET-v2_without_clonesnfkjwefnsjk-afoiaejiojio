//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define MAX_CONTENT_LENGTH 256

typedef struct {
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int is_deleted;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize_file_system(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_deleted = 0;
    }
}

void create_file(FileSystem *fs, const char *filename, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("Surprise! The file system is full, cannot create more files!\n");
        return;
    }
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_deleted && strcmp(fs->files[i].filename, filename) == 0) {
            printf("Surprise! Restoring the deleted file '%s'.\n", filename);
            strcpy(fs->files[i].content, content);
            fs->files[i].is_deleted = 0;
            return;
        }
    }

    strcpy(fs->files[fs->file_count].filename, filename);
    strncpy(fs->files[fs->file_count].content, content, MAX_CONTENT_LENGTH);
    fs->files[fs->file_count].is_deleted = 0;
    fs->file_count++;
    printf("Surprise! File '%s' created successfully!\n", filename);
}

void delete_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].filename, filename) == 0 && fs->files[i].is_deleted == 0) {
            fs->files[i].is_deleted = 1;
            printf("Surprise! File '%s' deleted successfully!\n", filename);
            return;
        }
    }
    printf("Oops! File '%s' does not exist or is already deleted.\n", filename);
}

void read_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].filename, filename) == 0 && fs->files[i].is_deleted == 0) {
            printf("Reading file '%s':\n%s\n", filename, fs->files[i].content);
            return;
        }
    }
    printf("Oops! File '%s' not found or deleted!\n", filename);
}

void list_files(FileSystem *fs) {
    printf("Current files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (!fs->files[i].is_deleted) {
            printf("- %s\n", fs->files[i].filename);
        }
    }
}

int main() {
    FileSystem fs;
    initialize_file_system(&fs);

    create_file(&fs, "file1.txt", "This is the content of file 1.");
    create_file(&fs, "file2.txt", "Surprise! Here is file 2.");
    list_files(&fs);

    read_file(&fs, "file1.txt");
    delete_file(&fs, "file1.txt");
    read_file(&fs, "file1.txt");
    list_files(&fs);

    create_file(&fs, "file1.txt", "This is a new content for file 1.");
    create_file(&fs, "file3.txt", "What a busy file system!");

    read_file(&fs, "file3.txt");
    list_files(&fs);

    delete_file(&fs, "file2.txt");
    create_file(&fs, "file2.txt", "Surprise! File 2 is back with new content.");
    
    read_file(&fs, "file2.txt");
    list_files(&fs);

    return 0;
}