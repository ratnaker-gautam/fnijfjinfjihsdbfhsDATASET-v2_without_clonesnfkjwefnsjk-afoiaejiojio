//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define MAX_CONTENT 256

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void init_file_system(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_used = 0;
    }
}

void create_file(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full. Cannot create more files.\n");
        return;
    }

    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used == 0) {
            strncpy(fs->files[i].name, name, MAX_FILENAME);
            strncpy(fs->files[i].content, content, MAX_CONTENT);
            fs->files[i].is_used = 1;
            fs->file_count++;
            printf("File '%s' created successfully.\n", name);
            return;
        }
    }
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].is_used = 0;
            fs->file_count--;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void list_files(FileSystem *fs) {
    printf("Listing files:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

void read_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            printf("Content of file '%s': %s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void display_menu() {
    printf("\n--- Simple File System Menu ---\n");
    printf("1. Create File\n");
    printf("2. Delete File\n");
    printf("3. List Files\n");
    printf("4. Read File\n");
    printf("5. Exit\n");
    printf("-------------------------------\n");
    printf("Choose an option: ");
}

int main() {
    FileSystem fs;
    init_file_system(&fs);
    int choice;
    char filename[MAX_FILENAME];
    char content[MAX_CONTENT];

    while (1) {
        display_menu();
        scanf("%d", &choice);
        getchar(); // Clear the newline character from input buffer

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                printf("Enter content: ");
                fgets(content, MAX_CONTENT, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                create_file(&fs, filename, content);
                break;
            case 2:
                printf("Enter filename to delete: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                delete_file(&fs, filename);
                break;
            case 3:
                list_files(&fs);
                break;
            case 4:
                printf("Enter filename to read: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                read_file(&fs, filename);
                break;
            case 5:
                printf("Exiting the file system simulation.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}