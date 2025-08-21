//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILENAME 20
#define MAX_CONTENT 256

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    time_t created_at;
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize(FileSystem* fs) {
    fs->file_count = 0;
}

void create_file(FileSystem* fs, const char* name, const char* content) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: File system is full.\n");
        return;
    }
    File* f = &fs->files[fs->file_count];
    strncpy(f->name, name, MAX_FILENAME);
    strncpy(f->content, content, MAX_CONTENT);
    f->created_at = time(NULL);
    f->size = strlen(content);
    fs->file_count++;
    printf("File '%s' created successfully.\n", name);
}

void read_file(FileSystem* fs, const char* name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("File: %s\nContent:\n%s\nSize: %d bytes\nCreated at: %s",
                   fs->files[i].name, fs->files[i].content, fs->files[i].size, ctime(&fs->files[i].created_at));
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void edit_file(FileSystem* fs, const char* name, const char* new_content) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            strncpy(fs->files[i].content, new_content, MAX_CONTENT);
            fs->files[i].size = strlen(new_content);
            printf("File '%s' edited successfully.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void delete_file(FileSystem* fs, const char* name) {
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
    printf("Error: File '%s' not found.\n", name);
}

void list_files(FileSystem* fs) {
    if (fs->file_count == 0) {
        printf("No files in the system.\n");
        return;
    }
    printf("Files in File System:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s (Size: %d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

int main() {
    FileSystem fs;
    initialize(&fs);

    create_file(&fs, "file1.txt", "Hello, this is file 1.");
    create_file(&fs, "file2.txt", "And this is file 2.");
    list_files(&fs);

    read_file(&fs, "file1.txt");
    edit_file(&fs, "file1.txt", "Updated content for file 1.");
    read_file(&fs, "file1.txt");

    delete_file(&fs, "file2.txt");
    list_files(&fs);
    
    delete_file(&fs, "file1.txt");
    list_files(&fs);

    return 0;
}