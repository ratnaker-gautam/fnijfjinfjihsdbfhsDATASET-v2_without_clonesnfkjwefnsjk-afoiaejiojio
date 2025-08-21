//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_SIZE 50
#define CONTENT_SIZE 256

typedef struct {
    char name[FILENAME_SIZE];
    char content[CONTENT_SIZE];
    int is_open;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize_fs(FileSystem *fs) {
    fs->file_count = 0;
}

void create_file(FileSystem *fs, const char *name) {
    if (fs->file_count >= MAX_FILES) {
        printf("File limit reached, cannot create more files.\n");
        return;
    }
    strcpy(fs->files[fs->file_count].name, name);
    fs->files[fs->file_count].is_open = 0; // Initially closed
    fs->files[fs->file_count].content[0] = '\0'; // Empty content
    fs->file_count++;
    printf("File '%s' created successfully.\n", name);
}

void open_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].is_open = 1;
            printf("File '%s' is now open.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void write_file(FileSystem *fs, const char *name, const char *content) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            if (fs->files[i].is_open) {
                strncpy(fs->files[i].content, content, CONTENT_SIZE);
                printf("Content written to file '%s'.\n", name);
                return;
            } else {
                printf("File '%s' is not open for writing.\n", name);
                return;
            }
        }
    }
    printf("File '%s' not found.\n", name);
}

void read_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            if (fs->files[i].is_open) {
                printf("Content of file '%s': %s\n", name, fs->files[i].content);
                return;
            } else {
                printf("File '%s' is not open for reading.\n", name);
                return;
            }
        }
    }
    printf("File '%s' not found.\n", name);
}

void close_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].is_open = 0;
            printf("File '%s' is now closed.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void list_files(FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files in the system.\n");
        return;
    }
    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s (%s)\n", fs->files[i].name, fs->files[i].is_open ? "Open" : "Closed");
    }
}

int main() {
    FileSystem fs;
    initialize_fs(&fs);

    create_file(&fs, "poem.txt");
    create_file(&fs, "story.txt");

    list_files(&fs);

    open_file(&fs, "poem.txt");
    write_file(&fs, "poem.txt", "Roses are red, violets are blue...");
    read_file(&fs, "poem.txt");
    
    close_file(&fs, "poem.txt");
    open_file(&fs, "story.txt");
    write_file(&fs, "story.txt", "Once upon a time in a land far away...");
    read_file(&fs, "story.txt");

    close_file(&fs, "story.txt");

    list_files(&fs);

    return 0;
}