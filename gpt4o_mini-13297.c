//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define MAX_CONTENT 256

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void init_file_system(FileSystem *fs) {
    fs->file_count = 0;
}

void create_file(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return;
    }
    
    File *new_file = &fs->files[fs->file_count++];
    strncpy(new_file->name, name, MAX_FILENAME);
    strncpy(new_file->content, content, MAX_CONTENT);
    new_file->size = strlen(content);
    
    printf("File '%s' created with content: '%s'\n", name, content);
}

void read_file(const FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Reading file '%s':\n%s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            // Shift files left to delete the file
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

void list_files(const FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files available.\n");
        return;
    }
    
    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s (Size: %d)\n", fs->files[i].name, fs->files[i].size);
    }
}

void simulate_file_system() {
    FileSystem fs;
    init_file_system(&fs);
    
    create_file(&fs, "file1.txt", "This is the content of file1.");
    create_file(&fs, "file2.txt", "Hello, World! This is file2!");
    list_files(&fs);
    
    read_file(&fs, "file1.txt");
    read_file(&fs, "file3.txt");
    
    delete_file(&fs, "file1.txt");
    list_files(&fs);
    
    delete_file(&fs, "file1.txt");
    create_file(&fs, "file3.txt", "Here comes file3...");
    list_files(&fs);
    read_file(&fs, "file3.txt");
}

int main() {
    simulate_file_system();
    return 0;
}