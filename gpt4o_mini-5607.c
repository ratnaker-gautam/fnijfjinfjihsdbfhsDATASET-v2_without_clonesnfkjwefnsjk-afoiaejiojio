//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILE_NAME_LENGTH 50

typedef enum {
    FILE_TYPE_TEXT,
    FILE_TYPE_IMAGE,
    FILE_TYPE_AUDIO,
    FILE_TYPE_VIDEO,
    FILE_TYPE_UNKNOWN
} FileType;

typedef struct {
    char name[FILE_NAME_LENGTH];
    FileType type;
    size_t size; // in bytes
} File;

typedef struct {
    char name[FILE_NAME_LENGTH];
    File files[MAX_FILES];
    int file_count;
} Directory;

void init_directory(Directory *dir, const char *name) {
    strncpy(dir->name, name, FILE_NAME_LENGTH);
    dir->file_count = 0;
}

FileType get_file_type(const char *filename) {
    if (strstr(filename, ".txt")) {
        return FILE_TYPE_TEXT;
    } else if (strstr(filename, ".jpg") || strstr(filename, ".png")) {
        return FILE_TYPE_IMAGE;
    } else if (strstr(filename, ".mp3") || strstr(filename, ".wav")) {
        return FILE_TYPE_AUDIO;
    } else if (strstr(filename, ".mp4") || strstr(filename, ".mkv")) {
        return FILE_TYPE_VIDEO;
    }
    return FILE_TYPE_UNKNOWN;
}

void add_file(Directory *dir, const char *name, size_t size) {
    if (dir->file_count < MAX_FILES) {
        strncpy(dir->files[dir->file_count].name, name, FILE_NAME_LENGTH);
        dir->files[dir->file_count].type = get_file_type(name);
        dir->files[dir->file_count].size = size;
        dir->file_count++;
    } else {
        printf("Error: Directory is full!\n");
    }
}

void display_directory(const Directory *dir) {
    printf("Directory: %s\n", dir->name);
    printf("Files:\n");
    for (int i = 0; i < dir->file_count; i++) {
        const File *f = &dir->files[i];
        printf("  - %s (Size: %zu bytes, Type: %d)\n", f->name, f->size, f->type);
    }
}

void remove_file(Directory *dir, const char *name) {
    for (int i = 0; i < dir->file_count; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            for (int j = i; j < dir->file_count - 1; j++) {
                dir->files[j] = dir->files[j + 1];
            }
            dir->file_count--;
            printf("File '%s' removed from directory '%s'.\n", name, dir->name);
            return;
        }
    }
    printf("Error: File '%s' not found in directory '%s'.\n", name, dir->name);
}

void search_file(const Directory *dir, const char *name) {
    for (int i = 0; i < dir->file_count; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            printf("File '%s' found in directory '%s' (Size: %zu bytes, Type: %d).\n",
                   name, dir->name, dir->files[i].size, dir->files[i].type);
            return;
        }
    }
    printf("File '%s' not found in directory '%s'.\n", name, dir->name);
}

void list_directory_files(const Directory *dir) {
    printf("Listed Files in Directory '%s':\n", dir->name);
    for (int i = 0; i < dir->file_count; i++) {
        printf(" > %s\n", dir->files[i].name);
    }
}

int main() {
    Directory myDir;
    init_directory(&myDir, "MyDirectory");

    add_file(&myDir, "document.txt", 2048);
    add_file(&myDir, "nature.jpg", 5120);
    add_file(&myDir, "song.mp3", 4096);
    add_file(&myDir, "movie.mp4", 10485760);

    display_directory(&myDir);
    
    list_directory_files(&myDir);

    search_file(&myDir, "song.mp3");
    remove_file(&myDir, "nature.jpg");
    
    display_directory(&myDir);
    
    return 0;
}