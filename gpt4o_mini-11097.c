//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define MAX_FILESIZE 1024

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_FILESIZE];
    int size;
    int is_deleted;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize(FileSystem *fs) {
    fs->file_count = 0;
}

void create_file(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full!\n");
        return;
    }
    if (strlen(name) >= MAX_FILENAME) {
        printf("Filename is too long!\n");
        return;
    }
    
    File *file = &fs->files[fs->file_count++];
    strcpy(file->name, name);
    strcpy(file->content, content);
    file->size = strlen(content);
    file->is_deleted = 0;
    printf("File '%s' created with content: %s\n", name, content);
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0 && !fs->files[i].is_deleted) {
            fs->files[i].is_deleted = 1;
            printf("File '%s' deleted.\n", name);
            return;
        }
    }
    printf("File '%s' not found or already deleted.\n", name);
}

void display_file_content(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0 && !fs->files[i].is_deleted) {
            printf("Content of file '%s': %s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found or deleted.\n", name);
}

void list_files(FileSystem *fs) {
    printf("Listing files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (!fs->files[i].is_deleted) {
            printf("File Name: %s, Size: %d bytes\n", fs->files[i].name, fs->files[i].size);
        }
    }
}

int main() {
    FileSystem fs;
    initialize(&fs);

    int choice;
    char name[MAX_FILENAME];
    char content[MAX_FILESIZE];

    while (1) {
        printf("\nFile System Menu:\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. Display File Content\n");
        printf("4. List Files\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // consume newline

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(name, MAX_FILENAME, stdin);
                name[strcspn(name, "\n")] = 0;  // remove newline

                printf("Enter file content: ");
                fgets(content, MAX_FILESIZE, stdin);
                content[strcspn(content, "\n")] = 0;  // remove newline

                create_file(&fs, name, content);
                break;

            case 2:
                printf("Enter file name to delete: ");
                fgets(name, MAX_FILENAME, stdin);
                name[strcspn(name, "\n")] = 0;  // remove newline
                
                delete_file(&fs, name);
                break;

            case 3:
                printf("Enter file name to display: ");
                fgets(name, MAX_FILENAME, stdin);
                name[strcspn(name, "\n")] = 0;  // remove newline
                
                display_file_content(&fs, name);
                break;

            case 4:
                list_files(&fs);
                break;

            case 5:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}