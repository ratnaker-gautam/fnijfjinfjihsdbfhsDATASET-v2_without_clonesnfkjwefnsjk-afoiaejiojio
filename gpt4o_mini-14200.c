//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define MAX_FILE_SIZE 1024 // in bytes

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_FILE_SIZE];
    int size;
} VirtualFile;

typedef struct {
    VirtualFile files[MAX_FILES];
    int file_count;
} VirtualFileSystem;

void init_file_system(VirtualFileSystem *fs) {
    fs->file_count = 0;
}

void create_file(VirtualFileSystem *fs, const char *name, const char *content) {
    if (fs->file_count < MAX_FILES) {
        VirtualFile *file = &fs->files[fs->file_count];
        strncpy(file->name, name, MAX_FILENAME_LENGTH);
        strncpy(file->content, content, MAX_FILE_SIZE);
        file->size = strlen(content);
        fs->file_count++;
        printf("File '%s' created successfully.\n", name);
    } else {
        printf("File system is full. Cannot create more files.\n");
    }
}

void read_file(VirtualFileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Reading file '%s':\n%s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void write_file(VirtualFileSystem *fs, const char *name, const char *content) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            strncpy(fs->files[i].content, content, MAX_FILE_SIZE);
            fs->files[i].size = strlen(content);
            printf("File '%s' updated successfully.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void delete_file(VirtualFileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void list_files(VirtualFileSystem *fs) {
    printf("Files in the virtual file system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

int main() {
    VirtualFileSystem fs;
    init_file_system(&fs);
    
    create_file(&fs, "file1.txt", "This is the content of file 1.");
    create_file(&fs, "file2.txt", "This is the content of file 2.");
    create_file(&fs, "file3.txt", "This is the content of file 3.");

    list_files(&fs);
    
    read_file(&fs, "file1.txt");
    write_file(&fs, "file1.txt", "Updated content for file 1.");
    read_file(&fs, "file1.txt");

    delete_file(&fs, "file2.txt");
    list_files(&fs);

    // Trying to delete a non-existent file
    delete_file(&fs, "file4.txt");

    return 0;
}